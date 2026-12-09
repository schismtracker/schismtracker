/**
 * sawa - tiny interface into ASIO-drivers
 * 
 * Copyright (C) 2025-2026 Paper
 *
 * This software is provided 'as-is', without any express or implied
 * warranty.  In no event will the authors be held liable for any damages
 * arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 * 3. This notice may not be removed or altered from any source distribution.
**/

/* Mac OS ASIO functions */

#include "sawa.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include <Files.h>
#include <CodeFragments.h>
#include <Resources.h>
#include <TextUtils.h>
#include <Folders.h>
#include <Processes.h>

struct ISawa {
	Handle handle;
	CFragConnectionID conn;
	short resfile;

	/* Function pointers loaded from the driver */
	SawaError (*Init)(void *unk1);
	SawaError (*Quit)(void);
	SawaError (*Start)(void);
	SawaError (*Stop)(void);
	SawaError (*GetChannels)(uint32_t *pinchns, uint32_t *poutchns);
	SawaError (*GetLatencies)(uint32_t *pinlatency, uint32_t *poutlatency);
	SawaError (*GetBufferSize)(uint32_t *pmin, uint32_t *pmax, uint32_t *pwanted, uint32_t *punknown);
	SawaError (*CheckSampleRate)(double rate);
	SawaError (*GetSampleRate)(double *prate);
	SawaError (*SetSampleRate)(double rate);
	SawaError (*GetClockSources)(struct SawaClockSource *srcs, uint32_t *size);
	SawaError (*SetClockSource)(uint32_t src);
	SawaError (*GetSamplePosition)(uint64_t *unk1, uint64_t *unk2);
	SawaError (*GetChannelInfo)(struct SawaChannelInfo *pinfo);
	SawaError (*CreateBuffers)(struct SawaBuffers *bufs, uint32_t numbufs, uint32_t buffer_size, struct SawaCreateBufferCallbacks *cbs);
	SawaError (*DestroyBuffers)(void);
	SawaError (*ControlPanel)(void);
	SawaError (*Future)(uint32_t which);
	SawaError (*OutputReady)(void);

	uint32_t ver; /* cached on init */
	char name[32];
	char errmsg[128];
};

static struct sawa_device {
	FSSpec spec;
	char *description; /* UTF-8 */
} *drivers = NULL;
static size_t drivers_size = 0;
static size_t drivers_alloc = 0;

static void Sawa_Mac_ClearDrivers(void)
{
	/* Clears the drivers list, but keeps the memory */
	size_t i;

	for (i = 0; i < drivers_size; i++)
		free(drivers[i].description);

	drivers_size = 0;
}

static void Sawa_Mac_FreeDrivers(void)
{
	/* Clear the list before anything else */
	Sawa_Mac_ClearDrivers();

	/* Now free the actual array and reset everything to defaults */
	free(drivers);

	drivers = NULL;
	drivers_alloc = 0;
}

static int Sawa_Mac_PathToFSSpec(const char *path, FSSpec *spec)
{
	size_t len;
	unsigned char ppath[256];

	len = strlen(path);
	if (len > 255)
		return 0;

	ppath[0] = len;
	memcpy(ppath + 1, path, len);

	return (FSMakeFSSpec(0, 0, ppath, spec) == noErr);
}

/* Grabs the current executable's path, and stores it in the
 * FSSpec pointed to by 'spec' */
static int Sawa_Mac_GetExecutablePath(FSSpec *spec)
{
	ProcessSerialNumber process;
	ProcessInfoRec process_info;

	process.highLongOfPSN = 0;
	process.lowLongOfPSN = kCurrentProcess;
	process_info.processInfoLength = sizeof(process_info);
	process_info.processName = NULL;
	process_info.processAppSpec = spec;

	if (GetProcessInformation(&process, &process_info) != noErr)
		return -1;

	return 0;
}

/* Modifies 'spec' in-place to point to the parent
 * directory of whatever was already in it. */
static int Sawa_Mac_GetParentPath(FSSpec *spec)
{
	CInfoPBRec cinfo;

	cinfo.dirInfo.ioNamePtr = spec->name;
	cinfo.dirInfo.ioVRefNum = spec->vRefNum;
	cinfo.dirInfo.ioFDirIndex = -1;
	cinfo.dirInfo.ioDrDirID = spec->parID;

	if (PBGetCatInfoSync(&cinfo) != noErr)
		return -1;

	spec->parID = cinfo.dirInfo.ioDrParID;
	return 0;
}

/* 'len' can be zero, in which case strlen is called on data */
static int Sawa_Mac_PascalStrAppend(unsigned char pstr[256],
	const char *data, size_t len)
{
	if (!len)
		return 0; /* do nothing */

	if ((pstr[0] + len) > 255)
		return -1;

	memcpy(pstr + 1 + pstr[0], data, len);
	pstr[0] += len;
	return 0;
}

/* Specialization of PascalStrAppend for pascal strings as
 * a source */
static int Sawa_Mac_PascalStrAppendP(unsigned char pdst[256],
	const unsigned char psrc[256])
{
	return Sawa_Mac_PascalStrAppend(pdst, psrc + 1, psrc[0]);
}

/* Copy data into a Pascal string */
static int Sawa_Mac_PascalStrCopy(unsigned char pstr[256],
	const char *data, size_t len)
{
	pstr[0] = 0;
	return Sawa_Mac_PascalStrAppend(pstr, data, len);
}

/* Convert a Pascal string to a C string on the heap,
 * and return the result */
static char *Sawa_Mac_PascalStrDup(unsigned char *pstr)
{
	char *q = malloc(pstr[0] + 1);
	if (q) {
		memcpy(q, pstr + 1, pstr[0]);
		q[pstr[0]] = 0;
	}
	return q;
}

void Sawa_DriverPoll(void)
{
	char DriverDirName[] = "\xD:ASIO Drivers";
	FSSpec spec;
	WDPBRec pb;

	/* Free any drivers we have already, but keep the allocation
	 * for the array, as it probably won't change. */
	Sawa_Mac_ClearDrivers();

	if (Sawa_Mac_GetExecutablePath(&spec) < 0)
		return;

	pb.ioNamePtr = DriverDirName;
	pb.ioVRefNum = spec.vRefNum;
	pb.ioWDDirID = spec.parID;
	pb.ioWDProcID = 0; /* I don't care */

	if (PBOpenWD(&pb, 0) != noErr)
		return;

	{
		CInfoPBRec pbr;
		unsigned char name[256];

		pbr.dirInfo.ioNamePtr = name;
		pbr.dirInfo.ioVRefNum = pb.ioVRefNum;
		pbr.dirInfo.ioDrDirID = 0;
		pbr.dirInfo.ioFDirIndex = 1;

		for (;;) {
			struct sawa_device *dev;

			name[0] = 0;

			if (PBGetCatInfo(&pbr, 0) != noErr)
				break; /* done */

			/* Append it to our drivers list.
			 * If we don't have any drivers, this will just
			 * allocate 4 (probably more than enough anyway) */
			if (drivers_size >= drivers_alloc) {
				drivers_alloc = (drivers_alloc)
					? (drivers_alloc * 2)
					/* sane default value I guess */
					: 4;

				dev = realloc(drivers, drivers_alloc * sizeof(struct sawa_device));
				if (!dev)
					break; /* ...we're probably screwed... */
			}

			dev = drivers + drivers_size;

			if (FSMakeFSSpec(pb.ioVRefNum, 0, name, &dev->spec) != noErr)
				continue; /* NO FREAKING WAY */

			/* FIXME: To do this properly, we have to
			 *  1. open the resource fork
			 *  2. read in the whole 'Sawa' resource
			 *  3. call GetResInfo to get the name
			 *  4. convert that name to UTF-8
			 * This will be okay for now though. */
			dev->description = Sawa_Mac_PascalStrDup(name);

			/* Increment this */
			pbr.dirInfo.ioFDirIndex++;
			/* and this */
			drivers_size++;
		}
	}

	(void)PBCloseWD(&pb, 0);
}

uint32_t Sawa_DriverCount(void)
{
	return drivers_size;
}

const char *Sawa_DriverDescription(uint32_t x)
{
	if (x >= drivers_size)
		return NULL;

	return drivers[x].description;
}

/* TODO when this was apart of schism it used to print out some
 * debugging information.
 *
 * It would be nice to find some way to reintroduce that */
ISawa *Sawa_DriverGet(uint32_t x)
{
	/* I'm not *really* happy with this. */
	ISawa *sawa;
	OSErr err;
	short resfile;
	short oldresfile;
	Handle res;
	uint32_t (*mainfunc)(void);
	Str255 errname;
	CFragConnectionID conn;

	if (x >= drivers_size)
		return NULL;

	resfile = FSpOpenResFile(&drivers[x].spec, fsRdPerm);
	if (resfile < 0)
		return NULL;

	/* back this up... */
	oldresfile = CurResFile();

	UseResFile(resfile);

	/* TODO we shouldn't have to keep the resource file around
	 * after this; see DetachResource docs.
	 *
	 * However, I'm keeping it around since the docs aren't very
	 * clear on how the memory is supposed to be released once
	 * detached from the Resource Manager. */
	res = GetResource('Sawa', 0);

	/* restore it before doing anytihng else */
	UseResFile(oldresfile);

	if (!res) {
		/* handle it */
		CloseResFile(resfile);
		return NULL;
	}
	HLock(res);
	err = GetMemFragment(*res, GetHandleSize(res),
		"\xd" "ASIO fragment", kReferenceCFrag, &conn,
		(Ptr *)&mainfunc, errname);
	HUnlock(res);

	/* We can do a little bit less redundant cleanup
	 * by allocating this here and checking for all of the
	 * failure conditions next */
	sawa = calloc(1, sizeof(*sawa));

	if ((err != noErr)
			|| (mainfunc && mainfunc() != 0x4153494F /* 'ASIO' */)
			|| !sawa) {
		free(sawa);
		ReleaseResource(res);
		CloseResFile(resfile);
		return NULL;
	}

#define LOAD_SYMBOL(name, namemangled) \
do { \
	unsigned char pname[256]; \
	CFragSymbolClass cls; \
\
	/* TODO check 'cls' and make sure we have the Right Thing */ \
	Sawa_Mac_PascalStrCopy(pname, #namemangled, sizeof(#namemangled) - 1); \
	err = FindSymbol(conn, pname, (Ptr *)&sawa->name, &cls); \
\
	if (err != noErr) { \
		free(sawa); \
		CloseConnection(&conn); \
		ReleaseResource(res); \
		CloseResFile(resfile); \
		return NULL; \
	} \
} while (0)

	LOAD_SYMBOL(OutputReady, ASIOOutputReady__Fv);
	LOAD_SYMBOL(Future, ASIOFuture__FlPv);
	LOAD_SYMBOL(ControlPanel, ASIOControlPanel__Fv);
	LOAD_SYMBOL(DestroyBuffers, ASIODisposeBuffers__Fv);
	LOAD_SYMBOL(CreateBuffers, ASIOCreateBuffers__FP14ASIOBufferInfollP13ASIOCallbacks);
	LOAD_SYMBOL(GetChannelInfo, ASIOGetChannelInfo__FP15ASIOChannelInfo);
	LOAD_SYMBOL(GetSamplePosition, ASIOGetSamplePosition__FP11ASIOSamplesP13ASIOTimeStamp);
	LOAD_SYMBOL(SetClockSource, ASIOSetClockSource__Fl);
	LOAD_SYMBOL(GetClockSources, ASIOGetClockSources__FP15ASIOClockSourcePl);
	LOAD_SYMBOL(SetSampleRate, ASIOSetSampleRate__Fd);
	LOAD_SYMBOL(GetSampleRate, ASIOGetSampleRate__FPd);
	LOAD_SYMBOL(CheckSampleRate, ASIOCanSampleRate__Fd);
	LOAD_SYMBOL(GetBufferSize, ASIOGetBufferSize__FPlPlPlPl);
	LOAD_SYMBOL(GetLatencies, ASIOGetLatencies__FPlPl);
	LOAD_SYMBOL(GetChannels, ASIOGetChannels__FPlPl);
	LOAD_SYMBOL(Stop, ASIOStop__Fv);
	LOAD_SYMBOL(Start, ASIOStart__Fv);
	LOAD_SYMBOL(Quit, ASIOExit__Fv);
	LOAD_SYMBOL(Init, ASIOInit__FP14ASIODriverInfo);

#undef LOAD_SYMBOL

	sawa->handle = res;
	sawa->conn = conn;
	sawa->resfile = resfile;

	return (ISawa *)sawa;
}

/* ------------------------------------------------------------------------ */
/* ISawa functions */

SawaError ISawa_Init(ISawa *This)
{
	SawaError err;
	unsigned char fake[168] __attribute__((__aligned__(4)));

	/* Set everything to zero
	 * This fixes weird issues. Something's definitely using whatever
	 * is getting put in ASIO_Init() as an input. */
	memset(fake, 0, sizeof(fake));

	err = This->Init(fake);

	/* driver version is stored 4 bytes in */
	memcpy(&This->ver, fake + 4, 4);
	/* driver name is stored directly after */
	memcpy(This->name, fake + 8, 32);
	/* error message is stored directly after */
	memcpy(This->errmsg, fake + 40, 128);

	return err;
}

void ISawa_Quit(ISawa *This)
{
	/* kill it all off! */
	This->Quit();
	CloseConnection(&This->conn);
	ReleaseResource(This->handle);
	CloseResFile(This->resfile);
	free(This);
}

void ISawa_GetDriverName(ISawa *This, char name[32])
{
	strncpy(name, This->name, 31);
	name[31] = 0;
}

uint32_t ISawa_GetDriverVersion(ISawa *This)
{
	return This->ver;
}

void ISawa_GetErrorMessage(ISawa *This, char msg[128])
{
	strncpy(msg, This->errmsg, 127);
	msg[127] = 0;
}

SawaError ISawa_Start(ISawa *This)
{
	return This->Start();
}

SawaError ISawa_Stop(ISawa *This)
{
	return This->Stop();
}

SawaError ISawa_GetChannels(ISawa *This, uint32_t *pinchns, uint32_t *poutchns)
{
	return This->GetChannels(pinchns, poutchns);
}

SawaError ISawa_GetLatencies(ISawa *This, uint32_t *pinlatency, uint32_t *poutlatency)
{
	return This->GetLatencies(pinlatency, poutlatency);
}

SawaError ISawa_GetBufferSize(ISawa *This, uint32_t *pmin, uint32_t *pmax, uint32_t *pwanted, uint32_t *punknown)
{
	return This->GetBufferSize(pmin, pmax, pwanted, punknown);
}

SawaError ISawa_SupportsSampleRate(ISawa *This, double rate)
{
	return This->CheckSampleRate(rate);
}

SawaError ISawa_GetSampleRate(ISawa *This, double *prate)
{
	return This->GetSampleRate(prate);
}

SawaError ISawa_SetSampleRate(ISawa *This, double rate)
{
	return This->SetSampleRate(rate);
}

SawaError ISawa_GetClockSources(ISawa *This, struct SawaClockSource *srcs, uint32_t *size)
{
	return This->GetClockSources(srcs, size);
}

SawaError ISawa_SetClockSource(ISawa *This, uint32_t src)
{
	return This->SetClockSource(src);
}

SawaError ISawa_GetSamplePosition(ISawa *This, uint64_t *unk1, uint64_t *unk2)
{
	return This->GetSamplePosition(unk1, unk2);
}

SawaError ISawa_GetChannelInfo(ISawa *This, struct SawaChannelInfo *pinfo)
{
	return This->GetChannelInfo(pinfo);
}

SawaError ISawa_CreateBuffers(ISawa *This, struct SawaBuffers *bufs, uint32_t numbufs, uint32_t buffer_size, struct SawaCreateBufferCallbacks *cbs)
{
	return This->CreateBuffers(bufs, numbufs, buffer_size, cbs);
}

SawaError ISawa_DestroyBuffers(ISawa *This)
{
	return This->DestroyBuffers();
}

SawaError ISawa_ControlPanel(ISawa *This)
{
	return This->ControlPanel();
}

SawaError ISawa_Future(ISawa *This, uint32_t which)
{
	return This->Future(which);
}

SawaError ISawa_OutputReady(ISawa *This)
{
	return This->OutputReady();
}

int32_t Sawa_Init(void) { return 0; }
void Sawa_Quit(void)
{
	Sawa_Mac_FreeDrivers();
}
