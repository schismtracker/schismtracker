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

#include "test.h"
#include "test-tempfile.h"
#include "test-assertions.h"

#include "ieee-float.h"

/* Shared cases for all tests */
static const struct {
	/* Double value */
	double d;

	/* Exact expected byte representations */
	unsigned char b32[4];
	unsigned char b64[8];
	unsigned char b80[10];
} ieee_expected[] = {
	{0.25, "\x3e\x80\x00\x00", "\x3f\xd0\x00\x00\x00\x00\x00\x00", "\x3f\xfd\x80\x00\x00\x00\x00\x00\x00\x00"},
	{1.0,  "\x3f\x80\x00\x00", "\x3f\xf0\x00\x00\x00\x00\x00\x00", "\x3f\xff\x80\x00\x00\x00\x00\x00\x00\x00"},
	{-2.5, "\xc0\x20\x00\x00", "\xc0\x04\x00\x00\x00\x00\x00\x00", "\xc0\x00\xa0\x00\x00\x00\x00\x00\x00\x00"},
};

testresult_t test_float_decode_ieee_32(void)
{
	unsigned char b[4];
	size_t i;
	double d;

	for (i = 0; i < ARRAY_SIZE(ieee_expected); i++) {
		d = float_decode_ieee_32(ieee_expected[i].b32);
		ASSERT_PRINTF(d == ieee_expected[i].d, "d = %f, expect = %f", d, ieee_expected[i].d);
	}

	RETURN_PASS;
}

testresult_t test_float_encode_ieee_32(void)
{
	unsigned char b[4];
	size_t i;
	double d;

	for (i = 0; i < ARRAY_SIZE(ieee_expected); i++) {
		float_encode_ieee_32(ieee_expected[i].d, b);
		ASSERT(memcmp(ieee_expected[i].b32, b, sizeof(b)) == 0);
	}

	RETURN_PASS;
}

testresult_t test_float_decode_ieee_64(void)
{
	unsigned char b[8];
	size_t i;
	double d;

	for (i = 0; i < ARRAY_SIZE(ieee_expected); i++) {
		d = float_decode_ieee_64(ieee_expected[i].b64);
		ASSERT_PRINTF(d == ieee_expected[i].d, "d = %f, expect = %f", d, ieee_expected[i].d);
	}

	RETURN_PASS;
}

testresult_t test_float_encode_ieee_64(void)
{
	unsigned char b[8];
	size_t i;
	double d;

	for (i = 0; i < ARRAY_SIZE(ieee_expected); i++) {
		float_encode_ieee_64(ieee_expected[i].d, b);
		ASSERT(memcmp(ieee_expected[i].b64, b, sizeof(b)) == 0);
	}

	RETURN_PASS;
}

testresult_t test_float_decode_ieee_80(void)
{
	unsigned char b[10];
	size_t i;
	double d;

	for (i = 0; i < ARRAY_SIZE(ieee_expected); i++) {
		d = float_decode_ieee_80(ieee_expected[i].b80);
		ASSERT_PRINTF(d == ieee_expected[i].d, "d = %f, expect = %f", d, ieee_expected[i].d);
	}

	RETURN_PASS;
}

testresult_t test_float_encode_ieee_80(void)
{
	unsigned char b[10];
	size_t i;
	double d;

	for (i = 0; i < ARRAY_SIZE(ieee_expected); i++) {
		float_encode_ieee_80(ieee_expected[i].d, b);
		ASSERT(memcmp(ieee_expected[i].b80, b, sizeof(b)) == 0);
	}

	RETURN_PASS;
}
