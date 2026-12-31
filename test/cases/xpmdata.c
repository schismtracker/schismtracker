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
#include "test-vmem.h"

#include "video.h"

/* XPM from imagemagick.
 * converted from screenshot of dead space in my terminal. */

/* XPM */
static const char *pasted[] = {
/* columns rows colors chars-per-pixel */
"18 27 30 1 ",
"  c #2C313B",
". c #2D323B",
"X c #2C303C",
"o c #2D303C",
"O c #2C313C",
"+ c #2D313C",
"@ c #2C303D",
"# c #2C313D",
"$ c #2D313D",
"% c #2E313C",
"& c #2E313D",
"* c #2C323C",
"= c #2D323C",
"- c #2D333C",
"; c #2C323D",
": c #2D323D",
"> c #2D333D",
", c #2E323C",
"< c #2E323D",
"1 c #2F323D",
"2 c #2E333D",
"3 c #2F333D",
"4 c #2D313E",
"5 c #2E313E",
"6 c #2D323E",
"7 c #2D333E",
"8 c #2E323E",
"9 c #2F323E",
"0 c #2E333E",
"q c #2F333E",
/* pixels */
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::",
"::::::::::::::::::"
};

testresult_t test_xpmdata(void)
{
	uint32_t *pixels;
	int w, h, i;

	ASSERT(!xpmdata(pasted, &pixels, &w, &h));

	ASSERT(w == 18);
	ASSERT(h == 27);

	for (i = 0; i < (w*h); i++)
		ASSERT(pixels[i] == 0xff2d323d);

	free(pixels);

	RETURN_PASS;
}
