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

testresult_t test_charset_strlen(void)
{
	ASSERT(charset_strlen("\x00\x00\x00\xAA\x00\x00\x00", CHARSET_UCS4) == 1);
	RETURN_PASS;
}

testresult_t test_charset_strcmp(void)
{
	ASSERT(charset_strcmp("\x01", CHARSET_UTF8, "\x00\x00\x00\x01\x00\x00\x00", CHARSET_UCS4BE) == 0);
	RETURN_PASS;
}

testresult_t test_charset_strncmp(void)
{
	ASSERT(charset_strncmp("\x01\x02", CHARSET_UTF8, "\x01\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00", CHARSET_UCS4LE, 1) == 0);
	RETURN_PASS;
}

testresult_t test_charset_strcasecmp(void)
{
	ASSERT(charset_strcasecmp("\xc3\xa4", CHARSET_UTF8, "\xc3\x84", CHARSET_UTF8) == 0);
	RETURN_PASS;
}

testresult_t test_charset_strncasecmp(void)
{
	/* includes NUL termination character */
	ASSERT(charset_strncasecmp("\xc3\xa4", CHARSET_UTF8, "\xc3\x84", CHARSET_UTF8, 2) == 0);
	RETURN_PASS;
}

testresult_t test_charset_strncasecmplen(void)
{
	/* what is this function supposed to do re: NUL bytes? */
	ASSERT(charset_strncasecmplen("\xc3\xa4", CHARSET_UTF8, "\xc3\x84", CHARSET_UTF8, 1) == 1);
	RETURN_PASS;
}

testresult_t test_charset_strstr(void)
{
	const char *x = "\xc3\x84" "123";

	ASSERT(charset_strstr(x, CHARSET_UTF8, "A", CHARSET_UTF8) == NULL);
	ASSERT(charset_strstr(x, CHARSET_UTF8, "\xc3\x84", CHARSET_UTF8) == x);
	ASSERT(charset_strstr(x, CHARSET_UTF8, "123", CHARSET_UTF8) == (x + 2));

	RETURN_PASS;
}

testresult_t test_charset_strcasestr(void)
{
	const char *x = "\xC3\x84" "123";

	ASSERT(charset_strcasestr(x, CHARSET_UTF8, "a", CHARSET_UTF8) == NULL);
	ASSERT(charset_strcasestr(x, CHARSET_UTF8, "\xc3\xa4", CHARSET_UTF8) == x);
	ASSERT(charset_strcasestr(x, CHARSET_UTF8, "123", CHARSET_UTF8) == (x + 2));

	RETURN_PASS;
}

testresult_t test_charset_strverscmp(void)
{
	/* 001 should be before 10 */
	ASSERT(charset_strverscmp("001", CHARSET_UTF8, "10", CHARSET_WINDOWS1252) < 0);
	RETURN_PASS;
}

testresult_t test_charset_strcaseverscmp(void)
{
	ASSERT(charset_strcaseverscmp("A001", CHARSET_CP437, "a10", CHARSET_ITF) < 0);
	RETURN_PASS;
}

testresult_t test_charset_fnmatch(void)
{
	ASSERT(charset_fnmatch("\x2A\x00\x00\x00\x2E\x00\x00\x00I\x0\x0\x0T\x0\x0\x0\x0\x0\x0", CHARSET_UCS4LE, "A.IT", CHARSET_UTF8, 0) == 0);
	ASSERT(charset_fnmatch("\x2A\x00\x00\x00\x2E\x00\x00\x00i\x0\x0\x0t\x0\x0\x0\x0\x0\x0", CHARSET_UCS4LE, "A.IT", CHARSET_UTF8, CHARSET_FNM_CASEFOLD) == 0);
	ASSERT(charset_fnmatch("\x2E\x00\x00\x00I\x0\x0\x0T\x0\x0\x0\x0\x0\x0", CHARSET_UCS4LE, ".IT", CHARSET_UTF8, CHARSET_FNM_PERIOD) == 0);
	ASSERT(charset_fnmatch("\x2E\x00\x00\x00i\x0\x0\x0t\x0\x0\x0\x0\x0\x0", CHARSET_UCS4LE, ".IT", CHARSET_UTF8, CHARSET_FNM_PERIOD | CHARSET_FNM_CASEFOLD) == 0);
	ASSERT(charset_fnmatch("\x2E\x00\x00\x00I\x0\x0\x0T\x0\x0\x0\x0\x0\x0", CHARSET_UCS4LE, "IT", CHARSET_UTF8, CHARSET_FNM_PERIOD) != 0);
	RETURN_PASS;
}
