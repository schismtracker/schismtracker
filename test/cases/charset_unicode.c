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

/* Test composing Unicode chars */
testresult_t test_charset_compose_to_set(void)
{
	char *composed;

	composed = charset_compose_to_set("\x61\xCC\x88", CHARSET_UTF8, CHARSET_UTF8);
	REQUIRE(composed);

	ASSERT_PRINTF(strcmp(composed, "\xC3\xA4") == 0, "%s\n", composed);

	/* Don't care about memleaks if the assert fails */
	free(composed);

	RETURN_PASS;
}

/* Case fold + decompose */
testresult_t test_charset_case_fold_to_set(void)
{
	char *folded;

	folded = charset_case_fold_to_set("\xC3\x84", CHARSET_UTF8, CHARSET_UTF8);
	REQUIRE(folded);

	ASSERT_PRINTF(strcmp(folded, "\x61\xCC\x88") == 0, "%s\n", folded);

	free(folded);

	RETURN_PASS;
}
