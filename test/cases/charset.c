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
#include "test-assertions.h"

#include "charset.h"

#define TEST_CHARSET_ICONV_V2_BEGIN(name, inset, outset, str, expectoutput) \
	testresult_t test_charset_iconv_v2##name(void) \
	{ \
		static const char *expect = expectoutput; \
		struct charset_iconv_v2 *x; \
		char inbuf[sizeof(str)] = str; \
		char *inbufptr = inbuf; \
		size_t inbufsz = sizeof(inbuf); \
		char outbuf[sizeof(expectoutput)]; \
		char *outbufptr = outbuf; \
		size_t outbufsz = sizeof(outbuf); \
	\
		x = charset_iconv_v2_open(inset, outset, 0); \
		REQUIRE(x);

/* Does no checks */
#define TEST_CHARSET_ICONV_V2_END_FAIL \
		charset_iconv_v2_close(x); \
	\
		RETURN_PASS; \
	}

#define TEST_CHARSET_ICONV_V2_END \
		ASSERT(inbufptr == (inbuf + sizeof(inbuf))); \
		ASSERT(inbufsz == 0); \
		ASSERT(outbufptr == (outbuf + sizeof(outbuf))); \
		ASSERT(outbufsz == 0); \
	\
		ASSERT(memcmp(expect, outbuf, sizeof(outbuf)) == 0); \
	TEST_CHARSET_ICONV_V2_END_FAIL

#define TEST_STRING \
	"Hello, this is my test string in UTF-8 encoding\n" \
	"\0That is a NUL terminator to make sure we can properly" \
	"convert even after a NUL byte is encountered"

#define TEST_CHARSET_ICONV_V2(NAME, CHARSET_IN, CHARSET_OUT, DATA_IN, DATA_OUT) \
	TEST_CHARSET_ICONV_V2_BEGIN(NAME, CHARSET_IN, CHARSET_OUT, DATA_IN, DATA_OUT) \
	{ \
		charset_error_t r; \
	\
		r = charset_iconv_v2(x, &inbufptr, &inbufsz, &outbufptr, &outbufsz); \
		ASSERT_PRINTF(r >= 0, "%d", (int)r); \
	} \
	TEST_CHARSET_ICONV_V2_END

#define TEST_CHARSET_ICONV_V2_TWOWAY(LOWER_IN, LOWER_OUT, CHARSET_IN, CHARSET_OUT, DATA_IN, DATA_OUT) \
	TEST_CHARSET_ICONV_V2(_##LOWER_IN##_##LOWER_OUT, CHARSET_IN, CHARSET_OUT, DATA_IN, DATA_OUT) \
	TEST_CHARSET_ICONV_V2(_##LOWER_OUT##_##LOWER_IN, CHARSET_OUT, CHARSET_IN, DATA_OUT, DATA_IN)

/* Unicode... */
TEST_CHARSET_ICONV_V2_TWOWAY(utf8, utf16le, CHARSET_UTF8, CHARSET_UTF16LE, "\xC3\xA2", "\xE2\x00\0")
TEST_CHARSET_ICONV_V2_TWOWAY(utf8, utf16be, CHARSET_UTF8, CHARSET_UTF16BE, "\xC3\xA2", "\0\xE2\0")
TEST_CHARSET_ICONV_V2_TWOWAY(utf8, ucs4le, CHARSET_UTF8, CHARSET_UCS4LE, "\xC3\xA2", "\xE2\0\0\0\0\0\0")
TEST_CHARSET_ICONV_V2_TWOWAY(utf8, ucs4be, CHARSET_UTF8, CHARSET_UCS4BE, "\xC3\xA2", "\0\0\0\xE2\0\0\0")

/* European languages */
TEST_CHARSET_ICONV_V2_TWOWAY(cp437, ucs4be, CHARSET_CP437, CHARSET_UCS4BE, "\x80", "\x00\x00\x00\xC7\x00\x00\x00")
TEST_CHARSET_ICONV_V2(_windows1252_ucs4be, CHARSET_WINDOWS1252, CHARSET_UCS4BE, "\x80", "\x00\x00\x20\xAC\x00\x00\x00")

#ifdef SCHISM_WIN32
/* FIXME: Find some way to tell the ANSI code that we're running
 * a test, and to always assume Windows-1252; this would allow
 * testing the non-ASCII chars */
TEST_CHARSET_ICONV_V2_TWOWAY(utf8, ansi, CHARSET_UTF8, CHARSET_ANSI, "himynameiscarmenwinstead", "himynameiscarmenwinstead")
#endif

/* ------------------------------------------- */
/* Proper recovery from failure conditions. */

/* Like the above, but also tests calling between each char */
TEST_CHARSET_ICONV_V2_BEGIN(_partialbyte, CHARSET_UTF8, CHARSET_CP437, TEST_STRING, TEST_STRING)
{
	charset_error_t rc;
	size_t sz1 = outbufsz >> 1;

	outbufsz -= sz1;

	rc = charset_iconv_v2(x, &inbufptr, &inbufsz, &outbufptr, &sz1);
	ASSERT_PRINTF(rc == CHARSET_ERROR_NOTENOUGHSPACE, "%d", (int)rc);

	/* may have not filled the whole output buffer */
	outbufsz += sz1;

	rc = charset_iconv_v2(x, &inbufptr, &inbufsz, &outbufptr, &outbufsz);
	ASSERT_PRINTF(rc >= 0, "%zu %d", inbufsz, (int)rc);
}
TEST_CHARSET_ICONV_V2_END

/* Stress tests the case where we can decode a character, but there is
 * not enough space to store it. This is basically the same as above
 * but also tests when there *is* space in the buffer; just not enough
 * of it */
TEST_CHARSET_ICONV_V2_BEGIN(_partialcode, CHARSET_UTF8, CHARSET_UTF16BE, "\xC3\xA2", "\x00\xE2\0")
{
	/* ehhh */
	charset_error_t rc;
	size_t sz1 = 1;

	outbufsz -= sz1;

	rc = charset_iconv_v2(x, &inbufptr, &inbufsz, &outbufptr, &sz1);
	ASSERT_PRINTF(rc == CHARSET_ERROR_NOTENOUGHSPACE, "%d", (int)rc);

	outbufsz += sz1;

	rc = charset_iconv_v2(x, &inbufptr, &inbufsz, &outbufptr, &outbufsz);
	ASSERT_PRINTF(rc >= 0, "%zu %d %zu", inbufsz, (int)rc, outbufsz);
}
TEST_CHARSET_ICONV_V2_END

/* ------------------------------------------- */
/* Proper decode failures; reject invalid encodings */

#define TEST_CHARSET_ICONV_V2_INVALID(NAME, CHARSET_IN, DATA_IN) \
	/* Reject overlong UTF-8 encodings */ \
	TEST_CHARSET_ICONV_V2_BEGIN(NAME, CHARSET_IN, CHARSET_UCS4LE, DATA_IN, "\0\0\0\0\0\0\0\0\0\0\0\0\0") \
	{ \
		charset_error_t rc; \
	\
		rc = charset_iconv_v2(x, &inbufptr, &inbufsz, &outbufptr, &outbufsz); \
		ASSERT_PRINTF(rc == CHARSET_ERROR_DECODE, "%d", (int)rc); \
	} \
	TEST_CHARSET_ICONV_V2_END_FAIL

TEST_CHARSET_ICONV_V2_INVALID(_utf8_overlong, CHARSET_UTF8, "\xC0\xAF")
TEST_CHARSET_ICONV_V2_INVALID(_utf16_truncated, CHARSET_UTF16BE, "\xD8\x00\x00\x0A\0")
