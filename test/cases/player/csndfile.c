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

/* that boy ain't right */
#define CSF_READ_SAMPLE_TEST(NAME, DATA, OUTDATA, SAMPLES, SIZE_MULTIPLIER, FLAGS) \
	testresult_t test_csf_read_sample_##NAME(void) \
	{ \
		slurp_t fp; \
		song_sample_t smp; \
		uint32_t len; \
	\
		slurp_memstream(&fp, DATA, sizeof(DATA) - 1); \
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

/* 8-bit */
CSF_READ_SAMPLE_TEST(s8m, "\x80\x81", "\x80\x81", 2, 1, SF_LE | SF_M | SF_8 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u8m, "\x80\x81", "\x00\x01", 2, 1, SF_LE | SF_M | SF_8 | SF_PCMU);
CSF_READ_SAMPLE_TEST(d8m, "\x01\x02", "\x01\x03", 2, 1, SF_LE | SF_M | SF_8 | SF_PCMD);
CSF_READ_SAMPLE_TEST(s8si, "\x80\x81\x80\x81", "\x80\x81\x80\x81", 2, 2, SF_LE | SF_SI | SF_8 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u8si, "\x80\x81\x80\x81", "\x00\x01\x00\x01", 2, 2, SF_LE | SF_SI | SF_8 | SF_PCMU);
CSF_READ_SAMPLE_TEST(d8si, "\x01\x81\x02\x03", "\x01\x81\x03\x84", 2, 2, SF_LE | SF_SI | SF_8 | SF_PCMD);
CSF_READ_SAMPLE_TEST(s8ss, "\x80\x81\x80\x81", "\x80\x80\x81\x81", 2, 2, SF_LE | SF_SS | SF_8 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u8ss, "\x80\x81\x80\x81", "\x00\x00\x01\x01", 2, 2, SF_LE | SF_SS | SF_8 | SF_PCMU);
CSF_READ_SAMPLE_TEST(d8ss, "\x01\x81\x02\x03", "\x01\x02\x82\x05", 2, 2, SF_LE | SF_SS | SF_8 | SF_PCMD);

/* 16-bit little endian */
CSF_READ_SAMPLE_TEST(s16lem, "\x00\x80\x00\x81", "\x00\x80\x00\x81", 2, 2, SF_LE | SF_M | SF_16 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u16lem, "\x00\x80\x00\x81", "\x00\x00\x00\x01", 2, 2, SF_LE | SF_M | SF_16 | SF_PCMU);
CSF_READ_SAMPLE_TEST(d16lem, "\x00\x01\x00\x02", "\x00\x01\x00\x03", 2, 2, SF_LE | SF_M | SF_16 | SF_PCMD);
CSF_READ_SAMPLE_TEST(s16lesi, "\x00\x80\x00\x81\x00\x80\x00\x81", "\x00\x80\x00\x81\x00\x80\x00\x81", 2, 4, SF_LE | SF_SI | SF_16 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u16lesi, "\x00\x80\x00\x81\x00\x80\x00\x81", "\x00\x00\x00\x01\x00\x00\x00\x01", 2, 4, SF_LE | SF_SI | SF_16 | SF_PCMU);
CSF_READ_SAMPLE_TEST(d16lesi, "\x00\x01\x00\x81\x00\x02\x00\x03", "\x00\x01\x00\x81\x00\x03\x00\x84", 2, 4, SF_LE | SF_SI | SF_16 | SF_PCMD);
CSF_READ_SAMPLE_TEST(s16less, "\x00\x80\x00\x81\x00\x80\x00\x81", "\x00\x80\x00\x80\x00\x81\x00\x81", 2, 4, SF_LE | SF_SS | SF_16 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u16less, "\x00\x80\x00\x81\x00\x80\x00\x81", "\x00\x00\x00\x00\x00\x01\x00\x01", 2, 4, SF_LE | SF_SS | SF_16 | SF_PCMU);
CSF_READ_SAMPLE_TEST(d16less, "\x00\x01\x00\x81\x00\x02\x00\x03", "\x00\x01\x00\x02\x00\x82\x00\x05", 2, 4, SF_LE | SF_SS | SF_16 | SF_PCMD);

/* 16-bit big endian */
CSF_READ_SAMPLE_TEST(s16bem, "\x80\x00\x81\x00", "\x00\x80\x00\x81", 2, 2, SF_BE | SF_M | SF_16 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u16bem, "\x80\x00\x81\x00", "\x00\x00\x00\x01", 2, 2, SF_BE | SF_M | SF_16 | SF_PCMU);
CSF_READ_SAMPLE_TEST(d16bem, "\x01\x00\x02\x00", "\x00\x01\x00\x03", 2, 2, SF_BE | SF_M | SF_16 | SF_PCMD);
CSF_READ_SAMPLE_TEST(s16besi, "\x80\x00\x81\x00\x80\x00\x81\x00", "\x00\x80\x00\x81\x00\x80\x00\x81", 2, 4, SF_BE | SF_SI | SF_16 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u16besi, "\x80\x00\x81\x00\x80\x00\x81\x00", "\x00\x00\x00\x01\x00\x00\x00\x01", 2, 4, SF_BE | SF_SI | SF_16 | SF_PCMU);
CSF_READ_SAMPLE_TEST(d16besi, "\x01\x00\x81\x00\x02\x00\x03\x00", "\x00\x01\x00\x81\x00\x03\x00\x84", 2, 4, SF_BE | SF_SI | SF_16 | SF_PCMD);
CSF_READ_SAMPLE_TEST(s16bess, "\x80\x00\x81\x00\x80\x00\x81\x00", "\x00\x80\x00\x80\x00\x81\x00\x81", 2, 4, SF_BE | SF_SS | SF_16 | SF_PCMS);
CSF_READ_SAMPLE_TEST(u16bess, "\x80\x00\x81\x00\x80\x00\x81\x00", "\x00\x00\x00\x00\x00\x01\x00\x01", 2, 4, SF_BE | SF_SS | SF_16 | SF_PCMU);
CSF_READ_SAMPLE_TEST(d16bess, "\x01\x00\x81\x00\x02\x00\x03\x00", "\x00\x01\x00\x02\x00\x82\x00\x05", 2, 4, SF_BE | SF_SS | SF_16 | SF_PCMD);


