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

#ifndef UTIL_VEC_H_
#define UTIL_VEC_H_

/* final ptr func prototypes (shared between util.c and util-altivec.c) */
typedef void (*minmax_8_final_spec)(const int8_t *amin, const int8_t *amax, int8_t *pmin, int8_t *pmax, size_t sz, size_t stride);
typedef void (*minmax_16_final_spec)(const int16_t *amin, const int16_t *amax, int16_t *pmin, int16_t *pmax, size_t sz, size_t stride);
typedef void (*minmax_32_final_spec)(const int32_t *amin, const int32_t *amax, int32_t *pmin, int32_t *pmax, size_t sz, size_t stride);

#define MINMAX_INTRINSICS_EX_EX(EXTERN, ATTRIBUTES, NAME, TYPE, BITS, SIZE, VARS, PREFIX, SUFFIX, PREPROCESS, SET1, LOADU, MIN, MAX, STORE, CAST) \
	ATTRIBUTES \
	EXTERN void minmax_##BITS##_##NAME(const int##BITS##_t *buf, size_t len, int##BITS##_t *min, int##BITS##_t *max, size_t stride, \
		minmax_##BITS##_final_spec final) \
	{ \
		size_t i; \
	\
		if (!len) return; /* wat */ \
	\
		if (len >= SIZE \
				&& stride < SIZE /* stride cannot be over SIZE */ \
				&& !(stride & (stride - 1))) /* stride must be a power of 2 */ \
		{ \
			size_t xlen; \
			TYPE vmin; \
			TYPE vmax; \
			__attribute__((__aligned__(SIZE * (BITS / 8)))) int##BITS##_t amin[SIZE]; \
			__attribute__((__aligned__(SIZE * (BITS / 8)))) int##BITS##_t amax[SIZE]; \
			VARS \
\
			PREFIX \
\
			/* load the min and unsign it */ \
			vmin = SET1(*min); \
			vmax = SET1(*max); \
\
			/* kludge it in */ \
			for (xlen = len / SIZE; xlen > 0; xlen--) { \
				TYPE x; \
\
				x = LOADU((const CAST)buf); \
				PREPROCESS \
\
				vmin = MIN(vmin, x); \
				vmax = MAX(vmax, x); \
\
				buf += SIZE; \
			} \
\
			len %= SIZE; \
\
			SUFFIX \
\
			/* TODO: do this in the actual vector so that \
			 * we can just extract the first value */ \
			STORE((CAST)amin, vmin); \
			STORE((CAST)amax, vmax); \
\
			final(amin, amax, min, max, SIZE, stride); \
		} \
\
		/* we can just reuse the same function */ \
		final(buf, buf, min, max, len, stride); \
	}

#define MINMAX_INTRINSICS_EX(EXTERN, TARGET, NAME, TYPE, BITS, SIZE, VARS, PREFIX, SUFFIX, PREPROCESS, SET1, LOADU, MIN, MAX, STORE) \
	MINMAX_INTRINSICS_EX_EX(EXTERN, __attribute__((__target__(#TARGET))), NAME, TYPE, BITS, SIZE, VARS, PREFIX, SUFFIX, PREPROCESS, SET1, LOADU, MIN, MAX, STORE, TYPE *)

#define MINMAX_INTRINSICS(TARGET, NAME, TYPE, BITS, SIZE, VARS, PREFIX, SUFFIX, PREPROCESS, SET1, LOADU, MIN, MAX, STORE) \
	MINMAX_INTRINSICS_EX(static, TARGET, NAME, TYPE, BITS, SIZE, VARS, PREFIX, SUFFIX, PREPROCESS, SET1, LOADU, MIN, MAX, STORE)

void minmax_8_altivec(const int8_t *buf, size_t len, int8_t *min, int8_t *max, size_t stride, minmax_8_final_spec final);
void minmax_16_altivec(const int16_t *buf, size_t len, int16_t *min, int16_t *max, size_t stride, minmax_16_final_spec final);

#endif

