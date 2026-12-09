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

#ifndef SAWA_INCL_H_
#define SAWA_INCL_H_

/* I don't care about C89 */
#include <stdint.h>

#ifdef _WIN32
# define SAWA_WIN32
#elif defined(macintosh) || defined(Macintosh) || defined(__MACOS__)
# define SAWA_MAC
#else
# error unsupported platform
#endif

/* __cdecl is only supported on win32 */
#ifdef SAWA_WIN32
# define SAWA_CDECL __cdecl
#else
# define SAWA_CDECL
#endif

typedef uint32_t SawaBool; /* always 0 or 1 */

/* ------------------------------------------------------------------------ */
/* Most* ASIO functions return error in a 32-bit signed integer.
 * Negative values notate an error.
 * Errors that I have actually encountered are defined below.
 * There are likely more that I don't know about. */

#define SAWA_ERROR_SUCCESS (0)
/* returned by FL Studio ASIO for values 3, 9, 10, and 12
 * I'm assuming it's success, because it's positive :) */
#define SAWA_ERROR_FUTURE_SUCCESS (1061701536)
/* this gets returned with an invalid future selector ? */
#define SAWA_ERROR_FUTURE_INVALID (-1000)
#define SAWA_ERROR_INVALID_PARAMETER (-998)

/* caused by calling some functions without properly calling Sawa_Init() */
#define SAWA_ERROR_UNINITIALIZED (-997)

/* caused by calling CheckSampleRate() with a too low sample rate
 * (oddly enough, FlexASIO's SetSampleRate() doesn't return this
 * error, even when the sample rate is invalid. bug?) */
#define SAWA_ERROR_INVALID_RATE (-995)

/* returned by FL Studio ASIO if CreateBuffers() fails for whatever reason */
#define SAWA_ERROR_INTERNAL (-994)

typedef int32_t SawaError;

/* ------------------------------------------------------------------------ */
/* TODO: little-endian types are likely just big-endian bit-wise OR w/ 16. */

/* USB ASIO driver on Mac OS 9 */
#define SAWA_SAMPLE_TYPE_INT16BE   (0)
#define SAWA_SAMPLE_TYPE_INT24BE   (1)
#define SAWA_SAMPLE_TYPE_INT32BE   (2)

/* FlexASIO can do these four */
#define SAWA_SAMPLE_TYPE_INT16LE   (16)
#define SAWA_SAMPLE_TYPE_INT24LE   (17)
#define SAWA_SAMPLE_TYPE_INT32LE   (18)
#define SAWA_SAMPLE_TYPE_FLOAT32LE (19)
//#define SAWA_SAMPLE_TYPE_FLOAT64LE (20) // ?

typedef uint32_t SawaSampleType;

/* ------------------------------------------------------------------------ */

struct SawaClockSource {
	/* my ASIO drivers always fill this in with some random dummy data,
	 * and I have no idea what they're SUPPOSED to be */
	uint32_t unknown1; /* always 0x00000000 */
	uint32_t unknown2; /* always 0xFFFFFFFF */
	uint32_t unknown3; /* always 0xFFFFFFFF */
	uint32_t unknown4; /* always 0x00000001 */

	/* ASIO2WASAPI: strcpy_s(..., 0x20, "Internal clock"); */
	char name[32];
};

struct SawaBuffers {
	/* --- INPUT */
	SawaBool input;
	uint32_t channel;

	/* --- OUTPUT */
	void *ptrs[2];
};

struct SawaChannelInfo {
	/* --- INPUT */
	uint32_t index;
	SawaBool input;

	/* --- OUTPUT */
	SawaBool unknown1; /* Seems to always be 0 or 1 and is 32-bit */
	uint32_t unknown2; /* Seems to always be 0 ??? */
	SawaSampleType sample_type; /* One of the enum values #defined above */

	/* FlexASIO does strcpy_s with a cap of 0x20 into here */
	char name[32];
};

/* ------------------------------------------------------------------------ */
/* constants for buffer callback message handler.
 * classes range from 1..15; only ones I have actually figured out
 * are documented here. */

/* return 1 if the class is supported by the message handler */
#define SAWA_CLASS_SUPPORTS_CLASS (1)

/* return the ASIO interface version the client supports
 * this never passes any extra data (or none that i've seen anyway) */
#define SAWA_CLASS_ASIO_VERSION (2)

/* return 1 to get the driver to call buffer_flip_ex instead of
 * buffer_flip (added in a later version of the interface??) */
#define SAWA_CLASS_SUPPORTS_BUFFER_FLIP_EX (7)

struct SawaCreateBufferCallbacks {
	/* gets called any time the buffer is flipped
	 *
	 * buf: the buffer to fill
	 * unknown1: TODO */
	void (SAWA_CDECL *buffer_flip)(uint32_t buf, uint32_t unknown1);
	/* no idea what this one is; nothing I have calls it */
	void (SAWA_CDECL *unk2)(void);
	/* message handler:
	 * cls: class of message 'SAWA_CLASS_*'
	 * msg: the actual message itself
	 * unknown1: TODO
	 * unknown2: TODO */
	uint32_t (SAWA_CDECL *msg)(uint32_t cls, uint32_t msg, void *unknown1,
		void *unknown2);
	/* an expanded form of buffer_flip; takes in a pointer
	 * and returns one. I don't really know what it's for though. */
	void *(SAWA_CDECL *buffer_flip_ex)(void *unk1, uint32_t buf, uint32_t unk2);
};

/* ------------------------------------------------------------------------ */
/* ISawa functions */

typedef struct ISawa ISawa;

/* Initializes the ISawa structure.
 * Assume any and all function calls will fail if you DON'T call this.
 * This includes stuff like ISawa_GetDriverName, since that function
 * is "faked" under Macintosh. */
SawaError ISawa_Init(ISawa *This);
/* De-initializes the ISawa structure.
 * This functions also completely kills off the pointer, i.e. you should
 * not try to use the ISawa pointer after this. */
void ISawa_Quit(ISawa *This);
/* Get the driver name. */
void ISawa_GetDriverName(ISawa *This, char name[32]);
/* Get the driver version. */
uint32_t ISawa_GetDriverVersion(ISawa *This);
/* Get the last error message. */
void ISawa_GetErrorMessage(ISawa *This, char msg[128]);
/* Start/unpause playback */
SawaError ISawa_Start(ISawa *This);
/* Stop/pause playback */
SawaError ISawa_Stop(ISawa *This);
/* Gets the number of channels for input and output respectively. */
SawaError ISawa_GetChannels(ISawa *This, uint32_t *pinchns, uint32_t *poutchns);
/* Gets the latency in samples for input and output respectively. */
SawaError ISawa_GetLatencies(ISawa *This, uint32_t *pinlatency, uint32_t *poutlatency);
/* Gets the supported buffer size values.
 *  -- pmin: minimum supported buffer size.
 *  -- pmax: maximum supported buffer size.
 *  -- pwanted: the buffer size the driver wants you to use
 *  -- punknown: ??? */
SawaError ISawa_GetBufferSize(ISawa *This, uint32_t *pmin, uint32_t *pmax, uint32_t *pwanted, uint32_t *punknown);
/* Check whether a driver supports a given sample rate.
 *  -- rate: sample rate as a 64-bit IEEE floating-point number */
SawaError ISawa_SupportsSampleRate(ISawa *This, double rate);
/* Get the current sample rate the driver is using.
 *  -- prate: pointer to a 64-bit IEEE floating-point number receiving the sample rate */
SawaError ISawa_GetSampleRate(ISawa *This, double *prate);
/* Set the current sample rate the driver is using.
 *  -- rate: sample rate as a 64-bit IEEE floating-point number */
SawaError ISawa_SetSampleRate(ISawa *This, double rate);
/* Gets the supplied clock sources.
 * I'm not really sure what the point of this is, but hey, it's here.
 * None of these fields are documented at all, since I really can't be bothered.
 *  -- srcs: pointer to array of Sawa clock sources
 *  -- size: on input, the size of the array pointed to by 'srcs'
 *           on output, the actual number of items returned */
SawaError ISawa_GetClockSources(ISawa *This, struct SawaClockSource *srcs, uint32_t *size);
/* Sets the current clock source.
 *  -- src: ??? */
SawaError ISawa_SetClockSource(ISawa *This, uint32_t src);
/* Gets the current sample position.
 *  -- punk1: ???
 *  -- punk2: ??? */
SawaError ISawa_GetSamplePosition(ISawa *This, uint64_t *unk1, uint64_t *unk2);
/* Gets channel info.
 *  -- pinfo: see definition of the SawaChannelInfo struct for input
 *            and output parameters */
SawaError ISawa_GetChannelInfo(ISawa *This, struct SawaChannelInfo *pinfo);
/* Create buffers for playback/recording.
 *  -- bufs: pointer to array of SawaBuffer structures
 *           see definition of SawaBuffers struct for input/output params
 *  -- numbufs: number of elements in the array pointed to by 'bufs'
 *  -- buffer_size: the requested buffer size.
 *                  this must be within the bounds given by GetBufferSize
 *  -- cbs: pointer to a structure initialized with pointers to callback
 *          functions as described in the definition of
 *          'SawaCreateBufferCallbacks'.
 * WARNING: the 'cbs' pointer MUST be valid for the entirety of the lifetime
 * of the ISawa. Many drivers do NOT copy the data inside the pointer, but
 * simply copy the pointer itself. You should probably store this data as
 * a global or alongside the ISawa. */
SawaError ISawa_CreateBuffers(ISawa *This, struct SawaBuffers *bufs, uint32_t numbufs, uint32_t buffer_size, struct SawaCreateBufferCallbacks *cbs);
/* Destroys buffers previously allocated with ISawa_CreateBuffers. */
SawaError ISawa_DestroyBuffers(ISawa *This);
/* Opens the driver control panel. */
SawaError ISawa_ControlPanel(ISawa *This);
/* Polls for future additions to the driver. */
SawaError ISawa_Future(ISawa *This, uint32_t which);
/* Notifies the driver that any output buffers are ready for processing */
SawaError ISawa_OutputReady(ISawa *This);

/* ------------------------------------------------------------------------ */
/* Driver listing */

/* Polls for drivers */
void Sawa_DriverPoll(void);

/* Returns the current driver count.
 * Note that if you don't call Sawa_DriverPoll() before this,
 * this function will return 0. */
uint32_t Sawa_DriverCount(void);
/* This pointer is only guaranteed to be valid UNTIL the next call
 * into Sawa_DriverPoll.
 * Hopefully no one needs two parts of their program to interact
 * with this... */
const char *Sawa_DriverDescription(uint32_t x);
/* OS-specific poll for the driver.
 * This returns the pointer to the interface, but it is *not*
 * actually initialized yet. You must call ISawa_Init() before doing
 * anything important. */
ISawa *Sawa_DriverGet(uint32_t x);

/* ------------------------------------------------------------------------ */
/* Library initialization functions */

int32_t Sawa_Init(void);
void Sawa_Quit(void);

#endif /* SAWA_INCL_H_ */
