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

#include "charset.h"

/* helper funcs; converts the string if necessary. */
static void *conv_start(const void *in, charset_t inset, charset_t outset)
{
	void *r;

	/* if we already have a NULL ptr do nothing
	 * this allows passing the result of charset_iconv_easy into here */
	if (!in)
		return NULL;

	if (inset == outset)
		return (void *)in;

	return charset_iconv_easy(in, inset, outset);
}

static void conv_end(const void *in, charset_t inset, charset_t outset)
{
	if (inset == outset)
		return;

	free((void *)in);
}

/* `in` MUST have been allocated by malloc */
static void *finish(void *in, charset_t inset, charset_t outset)
{
	void *x = conv_start(in, inset, outset);
	if (in != x) free(in);
	return x;
}

#ifdef USE_UTF8PROC
# include <utf8proc.h>

static void *charset_map_to_utf8(const void *in, charset_t inset, utf8proc_option_t option)
{
	uint8_t *mapped;

	in = conv_start(in, inset, CHARSET_UTF8);
	if (!in)
		return NULL;

	int success = (utf8proc_map(in, 0, &mapped, option) >= 0);

	conv_end(in, inset, CHARSET_UTF8);

	return success ? mapped : NULL;
}

#define charset_map_to_set(in,inset,outset,option) \
	(finish(charset_map_to_utf8(in, inset, option), CHARSET_UTF8, outset))

void *charset_compose_to_set(const void *in, charset_t inset, charset_t outset)
{
	return charset_map_to_set(in, inset, outset, UTF8PROC_NULLTERM | UTF8PROC_COMPOSE);
}

void *charset_case_fold_to_set(const void *in, charset_t inset, charset_t outset)
{
	return charset_map_to_set(in, inset, outset, UTF8PROC_NULLTERM | UTF8PROC_CASEFOLD | UTF8PROC_DECOMPOSE);
}
#elif defined(USE_ICU)
# include <unicode/ustring.h>
# include <unicode/unorm2.h>

/* Wrap ICU's shitty APIs to turn it into something tolerable. */
# define UC_ALLOC(status, varbuf, varlen, inl) \
	*(status) = U_ZERO_ERROR; \
	\
	(varbuf) = NULL; (varlen) = 0; \
	(varlen) = (inl); \
	if (*(status) != U_BUFFER_OVERFLOW_ERROR && U_FAILURE(*(status))) \
		return NULL; \
	\
	*(status) = U_ZERO_ERROR; \
	\
	(varbuf) = malloc(((varlen)+1) * sizeof(UChar)); \
	if (!(varbuf)) \
		return NULL; \
	\
	(inl); \
	(varbuf)[varlen] = 0;

static UChar *alloc_unorm2_normalize(const UNormalizer2 *norm, const UChar *uc)
{
	UErrorCode status;
	UChar *ucnorm;
	int32_t len;

	if (!norm || !uc) return NULL;

	UC_ALLOC(&status, ucnorm, len, unorm2_normalize(norm, uc, -1, ucnorm, len, &status))

	return ucnorm;
}

static UChar *alloc_fold(const UChar *uc)
{
	UErrorCode status;
	UChar *ucfold;
	int32_t len;

	if (!uc) return NULL;

	UC_ALLOC(&status, ucfold, len, u_strFoldCase(ucfold, len, uc, -1, U_FOLD_CASE_DEFAULT, &status));

	return ucfold;
}

# undef UC_ALLOC

/* returns a normalized UTF-16 string */
static UChar *normalize(const UNormalizer2 *norm, const void *in, charset_t inset)
{
	UChar *uc, *ucnorm;

	uc = conv_start(in, inset, CHARSET_UTF16);
	if (!uc)
		return NULL;

	ucnorm = alloc_unorm2_normalize(norm, uc);

	conv_end(uc, inset, CHARSET_UTF16);

	return ucnorm;
}

void *charset_compose_to_set(const void *in, charset_t inset, charset_t outset)
{
	const UNormalizer2 *nfc;
	UErrorCode status;

	status = U_ZERO_ERROR;

	nfc = unorm2_getNFCInstance(&status);
	if (U_FAILURE(status))
		return NULL;

	/* Just have to pipe these two calls together */
	return finish(normalize(nfc, in, inset), CHARSET_UTF16, outset);
}

void *charset_case_fold_to_set(const void *in, charset_t inset, charset_t outset)
{
	const UNormalizer2 *nfd;
	UErrorCode status;
	UChar *uc, *ucfold;
	int32_t needed;

	status = U_ZERO_ERROR;

	nfd = unorm2_getNFDInstance(&status);
	if (U_FAILURE(status))
		return NULL;

	uc = normalize(nfd, in, inset);
	if (!uc)
		return NULL;

	ucfold = alloc_fold(uc);

	free(uc);

	return finish(ucfold, CHARSET_UTF16, outset);
}
#endif
