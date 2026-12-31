/*
 * Schism Tracker - a cross-platform Impulse Tracker clone
 * copyright (c) 2003-2005 Storlek <storlek@rigelseven.com>
 * copyright (c) 2005-2008 Mrs. Brisby <mrs.brisby@nimh.org>
 * copyright (c) 2009 Storlek & Mrs. Brisby
 * copyright (c) 2010-2012 Storlek
 * URL: http://schismtracker.org/
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include "headers.h"

#include "test.h"
#include "test-assertions.h"

#include "player/sndfile.h"
#include "slurp.h"

#ifdef WORDS_BIGENDIAN
static void swab_le(void *data, size_t len)
{
	unsigned char *d = data;

	len &= ~(size_t)1;

	for (; len >= 2; len -= 2) {
		unsigned char tmp;

		tmp = d[len - 1];
		d[len - 1] = d[len - 2];
		d[len - 2] = tmp;
	}
}
#else
# define swab_le(d,l) ((void)0)
#endif

#define CSF_WRITE_SAMPLE_TEST(NAME, DISKDATA, SMPDATA, SAMPLES, SIZE_MULTIPLIER, FLAGS, SMPFLAGS) \
	SCHISM_STATIC_ASSERT((sizeof(SMPDATA) - 1) == (SAMPLES * SIZE_MULTIPLIER), "size doesn't match up"); \
	\
	testresult_t test_csf_write_sample_##NAME(void) \
	{ \
		disko_t ds; \
		song_sample_t smp; \
	\
		smp.data = csf_allocate_sample(sizeof(SMPDATA) - 1); \
		memcpy(smp.data, SMPDATA, sizeof(SMPDATA) - 1); \
		smp.flags = (SMPFLAGS); \
		smp.length = (SAMPLES); \
	\
		/* Swab it if necessary */ \
		if (smp.flags & CHN_16BIT) \
			swab_le(smp.data, SAMPLES * SIZE_MULTIPLIER); \
	\
		REQUIRE(disko_memopen(&ds) >= 0); \
	\
		/* This mask param is so uniquely dumb. It's only for .mod!
		 * Why don't we just do it in that code instead! */ \
		ASSERT(csf_write_sample(&ds, &smp, FLAGS, UINT32_MAX) == (sizeof(DISKDATA) - 1)); \
	\
		csf_free_sample(smp.data); \
	\
		ASSERT_PRINTF(ds.length == (sizeof(DISKDATA) - 1), "%" PRIuSZ, ds.length); \
		ASSERT(memcmp(ds.data, DISKDATA, sizeof(DISKDATA) - 1) == 0); \
	\
		disko_memclose(&ds, 0); \
	\
		RETURN_PASS; \
	}

/* that boy ain't right */
#define CSF_READ_SAMPLE_TEST(NAME, DATA, OUTDATA, SAMPLES, SIZE_MULTIPLIER, FLAGS) \
	SCHISM_STATIC_ASSERT((sizeof(OUTDATA) - 1) == (SAMPLES * SIZE_MULTIPLIER), "size doesn't match up"); \
	\
	testresult_t test_csf_read_sample_##NAME(void) \
	{ \
		slurp_t fp; \
		song_sample_t smp; \
		uint32_t len, i; \
	\
		slurp_memstream(&fp, (const uint8_t *)DATA, sizeof(DATA) - 1); \
	\
		smp.flags = 0; \
		smp.length = (SAMPLES); \
		len = csf_read_sample(&smp, FLAGS, &fp); \
		ASSERT_PRINTF(len == (sizeof(DATA) - 1), "%u != %u\n", len, sizeof(DATA) - 1); \
		ASSERT(smp.length == (SAMPLES)); \
	\
		if (smp.flags & CHN_16BIT) \
			swab_le(smp.data, SAMPLES * SIZE_MULTIPLIER); \
	\
		ASSERT(memcmp(smp.data, OUTDATA, SAMPLES * SIZE_MULTIPLIER) == 0); \
	\
		csf_free_sample(smp.data); \
	\
		RETURN_PASS; \
	}

#define CSF_READ_WRITE_SAMPLE_TEST(NAME, DATA, OUTDATA, SAMPLES, SIZE_MULTIPLIER, FLAGS) \
	CSF_READ_SAMPLE_TEST(NAME, DATA, OUTDATA, SAMPLES, SIZE_MULTIPLIER, FLAGS) \
	CSF_WRITE_SAMPLE_TEST(NAME, DATA, OUTDATA, SAMPLES, SIZE_MULTIPLIER, FLAGS, ((((FLAGS) & SF_BIT_MASK) > SF_8) ? CHN_16BIT : 0) | ((((FLAGS) & SF_CHN_MASK) != SF_M) ? CHN_STEREO : 0))

/* 8-bit */
CSF_READ_WRITE_SAMPLE_TEST(s8m, "\x80\x81", "\x80\x81", 2, 1, SF_LE | SF_M | SF_8 | SF_PCMS);
CSF_READ_WRITE_SAMPLE_TEST(u8m, "\x80\x81", "\x00\x01", 2, 1, SF_LE | SF_M | SF_8 | SF_PCMU);
CSF_READ_WRITE_SAMPLE_TEST(d8m, "\x01\x02", "\x01\x03", 2, 1, SF_LE | SF_M | SF_8 | SF_PCMD);
CSF_READ_WRITE_SAMPLE_TEST(s8si, "\x80\x81\x80\x81", "\x80\x81\x80\x81", 2, 2, SF_LE | SF_SI | SF_8 | SF_PCMS);
CSF_READ_WRITE_SAMPLE_TEST(u8si, "\x80\x81\x80\x81", "\x00\x01\x00\x01", 2, 2, SF_LE | SF_SI | SF_8 | SF_PCMU);
CSF_READ_WRITE_SAMPLE_TEST(d8si, "\x01\x81\x02\x03", "\x01\x81\x03\x84", 2, 2, SF_LE | SF_SI | SF_8 | SF_PCMD);
CSF_READ_WRITE_SAMPLE_TEST(s8ss, "\x80\x81\x80\x81", "\x80\x80\x81\x81", 2, 2, SF_LE | SF_SS | SF_8 | SF_PCMS);
CSF_READ_WRITE_SAMPLE_TEST(u8ss, "\x80\x81\x80\x81", "\x00\x00\x01\x01", 2, 2, SF_LE | SF_SS | SF_8 | SF_PCMU);
CSF_READ_WRITE_SAMPLE_TEST(d8ss, "\x01\x81\x02\x03", "\x01\x02\x82\x05", 2, 2, SF_LE | SF_SS | SF_8 | SF_PCMD);

/* 16-bit little endian */
CSF_READ_WRITE_SAMPLE_TEST(s16lem, "\x00\x80\x00\x81", "\x00\x80\x00\x81", 2, 2, SF_LE | SF_M | SF_16 | SF_PCMS);
CSF_READ_WRITE_SAMPLE_TEST(u16lem, "\x00\x80\x00\x81", "\x00\x00\x00\x01", 2, 2, SF_LE | SF_M | SF_16 | SF_PCMU);
CSF_READ_WRITE_SAMPLE_TEST(d16lem, "\x00\x01\x00\x02", "\x00\x01\x00\x03", 2, 2, SF_LE | SF_M | SF_16 | SF_PCMD);
CSF_READ_WRITE_SAMPLE_TEST(s16lesi, "\x00\x80\x00\x81\x00\x80\x00\x81", "\x00\x80\x00\x81\x00\x80\x00\x81", 2, 4, SF_LE | SF_SI | SF_16 | SF_PCMS);
CSF_READ_WRITE_SAMPLE_TEST(u16lesi, "\x00\x80\x00\x81\x00\x80\x00\x81", "\x00\x00\x00\x01\x00\x00\x00\x01", 2, 4, SF_LE | SF_SI | SF_16 | SF_PCMU);
CSF_READ_WRITE_SAMPLE_TEST(d16lesi, "\x00\x01\x00\x81\x00\x02\x00\x03", "\x00\x01\x00\x81\x00\x03\x00\x84", 2, 4, SF_LE | SF_SI | SF_16 | SF_PCMD);
CSF_READ_WRITE_SAMPLE_TEST(s16less, "\x00\x80\x00\x81\x00\x80\x00\x81", "\x00\x80\x00\x80\x00\x81\x00\x81", 2, 4, SF_LE | SF_SS | SF_16 | SF_PCMS);
CSF_READ_WRITE_SAMPLE_TEST(u16less, "\x00\x80\x00\x81\x00\x80\x00\x81", "\x00\x00\x00\x00\x00\x01\x00\x01", 2, 4, SF_LE | SF_SS | SF_16 | SF_PCMU);
CSF_READ_WRITE_SAMPLE_TEST(d16less, "\x00\x01\x00\x81\x00\x02\x00\x03", "\x00\x01\x00\x02\x00\x82\x00\x05", 2, 4, SF_LE | SF_SS | SF_16 | SF_PCMD);

/* 16-bit big endian */
CSF_READ_WRITE_SAMPLE_TEST(s16bem, "\x80\x00\x81\x00", "\x00\x80\x00\x81", 2, 2, SF_BE | SF_M | SF_16 | SF_PCMS);
CSF_READ_WRITE_SAMPLE_TEST(u16bem, "\x80\x00\x81\x00", "\x00\x00\x00\x01", 2, 2, SF_BE | SF_M | SF_16 | SF_PCMU);
CSF_READ_WRITE_SAMPLE_TEST(d16bem, "\x01\x00\x02\x00", "\x00\x01\x00\x03", 2, 2, SF_BE | SF_M | SF_16 | SF_PCMD);
CSF_READ_WRITE_SAMPLE_TEST(s16besi, "\x80\x00\x81\x00\x80\x00\x81\x00", "\x00\x80\x00\x81\x00\x80\x00\x81", 2, 4, SF_BE | SF_SI | SF_16 | SF_PCMS);
CSF_READ_WRITE_SAMPLE_TEST(u16besi, "\x80\x00\x81\x00\x80\x00\x81\x00", "\x00\x00\x00\x01\x00\x00\x00\x01", 2, 4, SF_BE | SF_SI | SF_16 | SF_PCMU);
CSF_READ_WRITE_SAMPLE_TEST(d16besi, "\x01\x00\x81\x00\x02\x00\x03\x00", "\x00\x01\x00\x81\x00\x03\x00\x84", 2, 4, SF_BE | SF_SI | SF_16 | SF_PCMD);
CSF_READ_WRITE_SAMPLE_TEST(s16bess, "\x80\x00\x81\x00\x80\x00\x81\x00", "\x00\x80\x00\x80\x00\x81\x00\x81", 2, 4, SF_BE | SF_SS | SF_16 | SF_PCMS);
CSF_READ_WRITE_SAMPLE_TEST(u16bess, "\x80\x00\x81\x00\x80\x00\x81\x00", "\x00\x00\x00\x00\x00\x01\x00\x01", 2, 4, SF_BE | SF_SS | SF_16 | SF_PCMU);
CSF_READ_WRITE_SAMPLE_TEST(d16bess, "\x01\x00\x81\x00\x02\x00\x03\x00", "\x00\x01\x00\x02\x00\x82\x00\x05", 2, 4, SF_BE | SF_SS | SF_16 | SF_PCMD);

/* ------ 24-bit and 32-bit PCM
 *
 * Someone needs to take a good long hard look at this code and
 * figure out how to make it better. Ideally we would just read
 * everything in and shift it, but this tries to normalize
 * it and doesn't do a very good job at it. */

/* 24-bit little endian */
CSF_READ_SAMPLE_TEST(s24lem, "\x00\x00\x80\x00\x00\x81", "\x00\x80\x00\x81", 2, 2, SF_LE | SF_M | SF_24 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u24lem, "\x00\x00\x80\x00\x00\x81", "\x00\x00\x00\x80", 2, 2, SF_LE | SF_M | SF_24 | SF_PCMU);
CSF_READ_SAMPLE_TEST(s24lesi, "\x00\x00\x80\x00\x00\x81\x00\x00\x80\x00\x00\x81", "\x00\x80\x00\x81\x00\x80\x00\x81", 2, 4, SF_LE | SF_SI | SF_24 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u24lesi, "\x00\x00\x80\x00\x00\x81\x00\x00\x80\x00\x00\x81", "\x00\x00\x00\x80\x00\x00\x00\x80", 2, 4, SF_LE | SF_SI | SF_24 | SF_PCMU);
/* special case: no divide-by-zero when normalizing */
CSF_READ_SAMPLE_TEST(s24lem_zero, "\x00\x00\x00\x00\x00\x00", "\x00\x00\x00\x00", 2, 2, SF_LE | SF_M | SF_24 | SF_PCMS);

/* 24-bit big endian */
CSF_READ_SAMPLE_TEST(s24bem, "\x80\x00\x00\x81\x00\x00", "\x00\x80\x00\x81", 2, 2, SF_BE | SF_M | SF_24 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u24bem, "\x80\x00\x00\x81\x00\x00", "\x00\x00\x00\x80", 2, 2, SF_BE | SF_M | SF_24 | SF_PCMU);
CSF_READ_SAMPLE_TEST(s24besi, "\x80\x00\x00\x81\x00\x00\x80\x00\x00\x81\x00\x00", "\x00\x80\x00\x81\x00\x80\x00\x81", 2, 4, SF_BE | SF_SI | SF_24 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u24besi, "\x80\x00\x00\x81\x00\x00\x80\x00\x00\x81\x00\x00", "\x00\x00\x00\x80\x00\x00\x00\x80", 2, 4, SF_BE | SF_SI | SF_24 | SF_PCMU);

/* 32-bit little endian */
CSF_READ_SAMPLE_TEST(s32lem, "\x00\xFF\xFF\xFF\x00\x00\x00\x81", "\x00\xff\x00\x00", 2, 2, SF_LE | SF_M | SF_32 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u32lem, "\x00\x00\x00\x80\x00\x00\x00\x81", "\x00\x00\x00\x01", 2, 2, SF_LE | SF_M | SF_32 | SF_PCMU);
CSF_READ_SAMPLE_TEST(s32lesi, "\x00\x00\x00\x80\x00\x00\x00\x81\x00\x00\x00\x80\x00\x00\x00\x81", "\x00\x80\x00\x81\x00\x80\x00\x81", 2, 4, SF_LE | SF_SI | SF_32 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u32lesi, "\x00\x00\x00\x80\x00\x00\x00\x81\x00\x00\x00\x80\x00\x00\x00\x81", "\x00\x00\x00\x01\x00\x00\x00\x01", 2, 4, SF_LE | SF_SI | SF_32 | SF_PCMU);

/* 32-bit big endian */
CSF_READ_SAMPLE_TEST(s32bem, "\x80\x00\x00\x00\x81\x00\x00\x00", "\x00\x80\x00\x81", 2, 2, SF_BE | SF_M | SF_32 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u32bem, "\x80\x00\x00\x00\x81\x00\x00\x00", "\x00\x00\x00\x01", 2, 2, SF_BE | SF_M | SF_32 | SF_PCMU);
CSF_READ_SAMPLE_TEST(s32besi, "\x80\x00\x00\x00\x81\x00\x00\x00\x80\x00\x00\x00\x81\x00\x00\x00", "\x00\x80\x00\x81\x00\x80\x00\x81", 2, 4, SF_BE | SF_SI | SF_32 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u32besi, "\x80\x00\x00\x00\x81\x00\x00\x00\x80\x00\x00\x00\x81\x00\x00\x00", "\x00\x00\x00\x01\x00\x00\x00\x01", 2, 4, SF_BE | SF_SI | SF_32 | SF_PCMU);

/* 32-bit floating point */
CSF_READ_SAMPLE_TEST(f32bem, "\xbf\x80\x00\x00\x3f\x80\x00\x00", "\x00\x80\xFF\x7F", 2, 2, SF_BE | SF_M | SF_32 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f32besi, "\xbf\x80\x00\x00\x3f\x80\x00\x00", "\x00\x80\xFF\x7F", 1, 4, SF_BE | SF_SI | SF_32 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f32bess, "\xbf\x80\x00\x00\x3f\x80\x00\x00", "\x00\x80\xFF\x7F", 1, 4, SF_BE | SF_SS | SF_32 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f32lem, "\x00\x00\x80\xbf\x00\x00\x80\x3f", "\x00\x80\xFF\x7F", 2, 2, SF_LE | SF_M | SF_32 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f32lesi, "\x00\x00\x80\xbf\x00\x00\x80\x3f", "\x00\x80\xFF\x7F", 1, 4, SF_LE | SF_SI | SF_32 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f32less, "\x00\x00\x80\xbf\x00\x00\x80\x3f", "\x00\x80\xFF\x7F", 1, 4, SF_LE | SF_SS | SF_32 | SF_IEEE);

/* 64-bit floating point */
CSF_READ_SAMPLE_TEST(f64bem, "\xbf\xf0\x00\x00\x00\x00\x00\x00\x3f\xf0\x00\x00\x00\x00\x00\x00", "\x00\x80\xFF\x7F", 2, 2, SF_BE | SF_M | SF_64 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f64besi, "\xbf\xf0\x00\x00\x00\x00\x00\x00\x3f\xf0\x00\x00\x00\x00\x00\x00", "\x00\x80\xFF\x7F", 1, 4, SF_BE | SF_SI | SF_64 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f64bess, "\xbf\xf0\x00\x00\x00\x00\x00\x00\x3f\xf0\x00\x00\x00\x00\x00\x00", "\x00\x80\xFF\x7F", 1, 4, SF_BE | SF_SS | SF_64 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f64lem, "\x00\x00\x00\x00\x00\x00\xf0\xbf\x00\x00\x00\x00\x00\x00\xf0\x3f", "\x00\x80\xFF\x7F", 2, 2, SF_LE | SF_M | SF_64 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f64lesi, "\x00\x00\x00\x00\x00\x00\xf0\xbf\x00\x00\x00\x00\x00\x00\xf0\x3f", "\x00\x80\xFF\x7F", 1, 4, SF_LE | SF_SI | SF_64 | SF_IEEE);
CSF_READ_SAMPLE_TEST(f64less, "\x00\x00\x00\x00\x00\x00\xf0\xbf\x00\x00\x00\x00\x00\x00\xf0\x3f", "\x00\x80\xFF\x7F", 1, 4, SF_LE | SF_SS | SF_64 | SF_IEEE);

/* ------------------------------------------------------------------------ */
/* Compression. For the most part, these are all lifted verbatim from
 * logiclrd's pull request. That PR contained quite a lot of code that
 * was used to *generate* these samples, but that stuff isn't really
 * important. It's not like we bundle the code that was used to generate
 * the gzip compressed data in test/cases/slurp.c. (then again, that's
 * trivial to regenerate ;) */

#define LOGICLRD_SAMPLE_DATA_8BIT_MONO \
	"\x00\x02\x04\x06\x7a\x7c\x7e\xfe\xfc\xfa\x84\x82\x80"

#define LOGICLRD_SAMPLE_DATA_8BIT_STEREO \
	"\x00\x4c\x02\x4b\x04\x4a\x06\x49\x7a\x48\x7c\x47\x7e" \
	"\x46\xfe\x9c\xfc\xa6\xfa\xb0\x84\xba\x82\xc4\x80\xce"

#define LOGICLRD_SAMPLE_DATA_16BIT_MONO \
	"\x00\x00" \
	"\x00\x01" \
	"\x00\x03" \
	"\x00\x06" \
	"\x00\x0A" \
	"\x00\x0F" \
	"\xFF\x1F" \
	"\xFF\x3F" \
	"\xFF\x7F" \
	"\x01\x80" \
	"\x08\x80" \
	"\x10\x90" \
	"\x00\xA1" \
	"\x00\xC0" \
	"\x00\xE0" \
	"\x00\xF0" \
	"\xFF\xFF"

#define LOGICLRD_SAMPLE_DATA_16BIT_STEREO \
	"\x00\x00\x00\x08" \
	"\x00\x01\x00\x06" \
	"\x00\x03\x00\x04" \
	"\x00\x06\x00\x02" \
	"\x00\x0A\x00\x01" \
	"\x00\x0F\x10\x00" \
	"\xFF\x1F\x01\x00" \
	"\xFF\x3F\x00\x00" \
	"\xFF\x7F\xFF\xFF" \
	"\x01\x80\xF0\xFF" \
	"\x08\x80\x00\xFF" \
	"\x10\x90\x00\xF0" \
	"\x00\xA1\x00\xD0" \
	"\x00\xC0\x00\xB0" \
	"\x00\xE0\x00\x90" \
	"\x00\xF0\x00\x88" \
	"\xFF\xFF\x01\x80"

/* IT compression */
CSF_READ_SAMPLE_TEST(it214_8m, "\x0e\x00\x02\x21\x89\xa6\xf3\x93\x78\x40\x07\xfd\xfd\x15\xfd\x6c", LOGICLRD_SAMPLE_DATA_8BIT_MONO, 13, 1, SF_LE | SF_M | SF_8 | SF_IT214)
CSF_READ_SAMPLE_TEST(it215_8m, "\x0f\x00\x02\x21\x82\x96\x73\xe4\xf3\x7e\xfc\x1c\x04\x60\xa4\xe3\x03", LOGICLRD_SAMPLE_DATA_8BIT_MONO, 13, 1, SF_LE | SF_M | SF_8 | SF_IT215)
CSF_READ_SAMPLE_TEST(it214_8ss, "\x0e\x00\x02\x21\x89\xa6\xf3\x93\x78\x40\x07\xfd\xfd\x15\xfd\x6c\x0b\x00\x07\x99\xfa\xfe\x5f\x5b\x01\x2a\xa5\x94\x02", LOGICLRD_SAMPLE_DATA_8BIT_STEREO, 13, 2, SF_LE | SF_SS | SF_8 | SF_IT214)
CSF_READ_SAMPLE_TEST(it215_8ss, "\x0f\x00\x02\x21\x82\x96\x73\xe4\xf3\x7e\xfc\x1c\x04\x60\xa4\xe3\x03\x09\x00\x07\x99\x66\xf9\x40\x5f\xd1\xf2\x01", LOGICLRD_SAMPLE_DATA_8BIT_STEREO, 13, 2, SF_LE | SF_SS | SF_8 | SF_IT215)
CSF_READ_SAMPLE_TEST(it214_16m, "\x25\x00\x0b\x00\x01\x00\x20\x00\x04\x60\x00\x08\xa0\x0c\xf0\x1f\x02\x00\x04\x00\x48\x00\xe0\x00\x00\x01\x02\x1e\x02\xe0\x03\x00\xa4\x00\x10\x00\xfa\x7f\x00", LOGICLRD_SAMPLE_DATA_16BIT_MONO, 17, 2, SF_LE | SF_M | SF_16 | SF_IT214);
CSF_READ_SAMPLE_TEST(it215_16m, "\x23\x00\x09\x00\x01\x00\x08\x20\x80\x00\x02\xc8\xc0\xff\x85\x80\x07\x00\x10\x01\xe0\x02\x80\x00\x08\x74\x00\x08\x07\x80\x80\x02\x40\x00\x38\xff\x1b", LOGICLRD_SAMPLE_DATA_16BIT_MONO, 17, 2, SF_LE | SF_M | SF_16 | SF_IT215);
CSF_READ_SAMPLE_TEST(it214_16ss, "\x25\x00\x0b\x00\x01\x00\x20\x00\x04\x60\x00\x08\xa0\x0c\xf0\x1f\x02\x00\x04\x00\x48\x00\xe0\x00\x00\x01\x02\x1e\x02\xe0\x03\x00\xa4\x00\x10\x00\xfa\x7f\x00\x22\x00\x0c\x00\x01\x90\x00\x04\x30\x80\x01\x0c\x70\x88\xc7\x1f\x80\xff\xff\xc7\x87\x58\x10\x20\x0e\x00\x06\x00\x03\x80\x09\x80\x00\x38\x00\x03", LOGICLRD_SAMPLE_DATA_16BIT_STEREO, 17, 4, SF_LE | SF_SS | SF_16 | SF_IT214);
CSF_READ_SAMPLE_TEST(it215_16ss, "\x23\x00\x09\x00\x01\x00\x08\x20\x80\x00\x02\xc8\xc0\xff\x85\x80\x07\x00\x10\x01\xe0\x02\x80\x00\x08\x74\x00\x08\x07\x80\x80\x02\x40\x00\x38\xff\x1b\x1e\x00\x0c\x00\x01\x10\x80\x0d\x80\x00\x00\x00\x10\x04\xe1\x38\x00\x80\xfc\x1f\x13\x08\x1f\x03\xbc\xf8\x1f\x19\x00\xcb\xff\x02", LOGICLRD_SAMPLE_DATA_16BIT_STEREO, 17, 4, SF_LE | SF_SS | SF_16 | SF_IT215);

/* PTM */
CSF_READ_SAMPLE_TEST(ptm, "\x00\x00\x00\x01\xff\x03\xfd\x06\xfa\x0a\xf6\x0f\xf0\x20\xe0\x40\xc0\x80\x82\x7f\x88\x78\x90\x80\x70\xa1\x5f\xc0\x40\xe0\x20\xf0\x0f\x00", LOGICLRD_SAMPLE_DATA_16BIT_MONO, 17, 2, SF_LE | SF_M | SF_16 | SF_PTM);

/* MDL */
CSF_READ_SAMPLE_TEST(mdl_8m, "\x0c\x00\x00\x00\x42\x29\x05\x90\x95\x02\x10\xcf\x09\xd8\xe7\x00", LOGICLRD_SAMPLE_DATA_8BIT_MONO, 13, 1, SF_LE | SF_M | SF_8 | SF_MDL);
CSF_READ_SAMPLE_TEST(mdl_16m, "\x1f\x00\x00\x00\x00\x02\xc0\x00\x28\x00\x07\x20\x01\xec\x3f\xf1\x1f\xf1\x1f\xc4\x00\x83\x20\x20\x88\x00\x4c\x00\x3c\x00\x44\x00\xe2\x3f\x0f", LOGICLRD_SAMPLE_DATA_16BIT_MONO, 17, 2, SF_LE | SF_M | SF_16 | SF_MDL);
