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

#include "atomic.h"

/* NOTE: We only test the behavior of atomic functions here.
 * Unit-testing atomicity is impossible. We could maybe *fuzz*,
 * but atomicity isn't something you can test for. */

#define ATM_TESTS(variant, cast) \
	testresult_t test_atm##variant##_cmpxchg(void) \
	{ \
		struct atm##variant a; \
	\
		atm##variant##_store(&a, cast 0); \
	\
		ASSERT(atm##variant##_cmpxchg(&a, 0, cast 1)); \
		ASSERT(!atm##variant##_cmpxchg(&a, 0, cast 1)); \
		ASSERT(atm##variant##_load(&a) == cast 1); \
	\
		RETURN_PASS; \
	} \
	\
	testresult_t test_atm##variant##_load_store(void) \
	{ \
		struct atm##variant a; \
	\
		atm##variant##_store(&a, cast 67); \
	\
		ASSERT(atm##variant##_load(&a) == cast 67); \
	\
		RETURN_PASS; \
	}

#define ATM_ARITHMETIC_TESTS(variant, cast) \
	testresult_t test_atm##variant##_add(void) \
	{ \
		struct atm##variant a; \
	\
		atm##variant##_store(&a, cast 0); \
		ASSERT(atm##variant##_add(&a, 10) == cast 0); \
		ASSERT(atm##variant##_add(&a, 10) == cast 10); \
		ASSERT(atm##variant##_load(&a) == cast 20); \
	\
		RETURN_PASS; \
	} \
	testresult_t test_atm##variant##_sub(void) \
	{ \
		struct atm##variant a; \
	\
		atm##variant##_store(&a, cast 0); \
		ASSERT(atm##variant##_sub(&a, 10) == cast 0); \
		ASSERT(atm##variant##_sub(&a, 10) == cast -10); \
		ASSERT(atm##variant##_load(&a) == cast -20); \
	\
		RETURN_PASS; \
	}

ATM_TESTS(/* nothing (32-bit) */, (int32_t))
ATM_TESTS(64, (int64_t))
ATM_TESTS(_ptr, (void *)(intptr_t))

ATM_ARITHMETIC_TESTS(/* nothing */, (int32_t))
ATM_ARITHMETIC_TESTS(64, (int64_t))
