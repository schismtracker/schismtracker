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

#ifndef TEST_FUNC
# define TEST_FUNC(x) testresult_t x(void);
#endif

TEST_FUNC(test_atm_cmpxchg)
TEST_FUNC(test_atm_load_store)
TEST_FUNC(test_atm_add)
TEST_FUNC(test_atm_sub)
TEST_FUNC(test_atm64_cmpxchg)
TEST_FUNC(test_atm64_load_store)
TEST_FUNC(test_atm64_add)
TEST_FUNC(test_atm64_sub)
TEST_FUNC(test_atm_ptr_cmpxchg)
TEST_FUNC(test_atm_ptr_load_store)

TEST_FUNC(test_bshift_arithmetic)
TEST_FUNC(test_bshift_right_shift_negative)
TEST_FUNC(test_bshift_left_shift_overflow)

TEST_FUNC(test_bswap_16)
TEST_FUNC(test_bswap_32)
TEST_FUNC(test_bswap_64)
TEST_FUNC(test_babs8)
TEST_FUNC(test_babs16)
TEST_FUNC(test_babs32)
TEST_FUNC(test_babs64)
TEST_FUNC(test_bavgu8)
TEST_FUNC(test_bavgu16)
TEST_FUNC(test_bavgu32)
TEST_FUNC(test_bavgu64)
TEST_FUNC(test_bavgs8)
TEST_FUNC(test_bavgs16)
TEST_FUNC(test_bavgs32)
TEST_FUNC(test_bavgs64)
TEST_FUNC(test_bitarray)

/* charset_iconv_v2 -- conversions */
TEST_FUNC(test_charset_iconv_v2_utf8_utf16le)
TEST_FUNC(test_charset_iconv_v2_utf8_utf16be)
TEST_FUNC(test_charset_iconv_v2_utf8_ucs4le)
TEST_FUNC(test_charset_iconv_v2_utf8_ucs4be)
TEST_FUNC(test_charset_iconv_v2_utf16le_utf8)
TEST_FUNC(test_charset_iconv_v2_utf16be_utf8)
TEST_FUNC(test_charset_iconv_v2_ucs4le_utf8)
TEST_FUNC(test_charset_iconv_v2_ucs4be_utf8)
TEST_FUNC(test_charset_iconv_v2_cp437_ucs4be)
TEST_FUNC(test_charset_iconv_v2_windows1252_ucs4be)
TEST_FUNC(test_charset_iconv_v2_ucs4be_cp437)

TEST_FUNC(test_charset_iconv_v2_partialbyte)
TEST_FUNC(test_charset_iconv_v2_partialcode)
#ifdef SCHISM_WIN32
TEST_FUNC(test_charset_iconv_v2_utf8_ansi)
TEST_FUNC(test_charset_iconv_v2_ansi_utf8)
#endif

TEST_FUNC(test_charset_iconv_v2_utf8_overlong)
TEST_FUNC(test_charset_iconv_v2_utf16_truncated)

TEST_FUNC(test_charset_compose_to_set)
TEST_FUNC(test_charset_case_fold_to_set)

TEST_FUNC(test_charset_strlen)
TEST_FUNC(test_charset_strcmp)
TEST_FUNC(test_charset_strncmp)
TEST_FUNC(test_charset_strcasecmp)
TEST_FUNC(test_charset_strncasecmp)
TEST_FUNC(test_charset_strncasecmplen)
TEST_FUNC(test_charset_strstr)
TEST_FUNC(test_charset_strcasestr)
TEST_FUNC(test_charset_strverscmp)
TEST_FUNC(test_charset_strcaseverscmp)
TEST_FUNC(test_charset_fnmatch)

TEST_FUNC(test_sanity_time)

TEST_FUNC(test_str_from_num_thousands_0)
TEST_FUNC(test_str_from_num_thousands_999)
TEST_FUNC(test_str_from_num_thousands_1_000)
TEST_FUNC(test_str_from_num_thousands_999_999)
TEST_FUNC(test_str_from_num_thousands_1_000_000)
TEST_FUNC(test_str_from_num_thousands_999_999_999)
TEST_FUNC(test_str_from_num_thousands_1_000_000_000)
TEST_FUNC(test_str_from_num_thousands_int32_min)
TEST_FUNC(test_str_from_num_thousands_int32_max)
TEST_FUNC(test_str_from_num_thousands_digits_1_positive)
TEST_FUNC(test_str_from_num_thousands_digits_2_positive)
TEST_FUNC(test_str_from_num_thousands_digits_3_positive)
TEST_FUNC(test_str_from_num_thousands_digits_4_positive)
TEST_FUNC(test_str_from_num_thousands_digits_5_positive)
TEST_FUNC(test_str_from_num_thousands_digits_6_positive)
TEST_FUNC(test_str_from_num_thousands_digits_7_positive)
TEST_FUNC(test_str_from_num_thousands_digits_8_positive)
TEST_FUNC(test_str_from_num_thousands_digits_9_positive)
TEST_FUNC(test_str_from_num_thousands_digits_10_positive)
TEST_FUNC(test_str_from_num_thousands_digits_1_negative)
TEST_FUNC(test_str_from_num_thousands_digits_2_negative)
TEST_FUNC(test_str_from_num_thousands_digits_3_negative)
TEST_FUNC(test_str_from_num_thousands_digits_4_negative)
TEST_FUNC(test_str_from_num_thousands_digits_5_negative)
TEST_FUNC(test_str_from_num_thousands_digits_6_negative)
TEST_FUNC(test_str_from_num_thousands_digits_7_negative)
TEST_FUNC(test_str_from_num_thousands_digits_8_negative)
TEST_FUNC(test_str_from_num_thousands_digits_9_negative)
TEST_FUNC(test_str_from_num_thousands_digits_10_negative)

TEST_FUNC(test_str_from_num_0_1)
TEST_FUNC(test_str_from_num_0_10)
TEST_FUNC(test_str_from_num_0_100)
TEST_FUNC(test_str_from_num_0_1000)
TEST_FUNC(test_str_from_num_0_10000)
TEST_FUNC(test_str_from_num_0_100000)
TEST_FUNC(test_str_from_num_0_1000000)
TEST_FUNC(test_str_from_num_0_10000000)
TEST_FUNC(test_str_from_num_0_100000000)
TEST_FUNC(test_str_from_num_0_1000000000)
TEST_FUNC(test_str_from_num_2_1)
TEST_FUNC(test_str_from_num_4_5)
TEST_FUNC(test_str_from_num_9_9)

TEST_FUNC(test_str_from_num_signed_0_1)
TEST_FUNC(test_str_from_num_signed_0_10)
TEST_FUNC(test_str_from_num_signed_0_100)
TEST_FUNC(test_str_from_num_signed_0_1000)
TEST_FUNC(test_str_from_num_signed_0_10000)
TEST_FUNC(test_str_from_num_signed_0_100000)
TEST_FUNC(test_str_from_num_signed_0_1000000)
TEST_FUNC(test_str_from_num_signed_0_10000000)
TEST_FUNC(test_str_from_num_signed_0_100000000)
TEST_FUNC(test_str_from_num_signed_0_1000000000)
TEST_FUNC(test_str_from_num_signed_2_1)
TEST_FUNC(test_str_from_num_signed_4_5)
TEST_FUNC(test_str_from_num_signed_9_9)
TEST_FUNC(test_str_from_num_signed_3_neg9)
TEST_FUNC(test_str_from_num_signed_5_neg9)
TEST_FUNC(test_str_from_num_signed_9_neg9)

TEST_FUNC(test_str_get_num_lines_wow_LF)
TEST_FUNC(test_str_get_num_lines_wow)
TEST_FUNC(test_str_get_num_lines_wow_CRLF)
TEST_FUNC(test_str_get_num_lines_wow_CRLF_hai_LF)
TEST_FUNC(test_str_get_num_lines_nice_LF_CRLF)
TEST_FUNC(test_str_get_num_lines_awesome_CRLF_LF)
TEST_FUNC(test_str_get_num_lines_awesome_CR_hai_LF)

TEST_FUNC(test_str_concat_123456789012)
TEST_FUNC(test_str_concat_123ok67)

TEST_FUNC(test_str_dup)
TEST_FUNC(test_str_trim)

TEST_FUNC(test_slurp)
TEST_FUNC(test_slurp_memstream)
TEST_FUNC(test_slurp_2memstream)
TEST_FUNC(test_slurp_sf2)
TEST_FUNC(test_slurp_stdio)
#ifdef SCHISM_WIN32
TEST_FUNC(test_slurp_win32)
TEST_FUNC(test_slurp_win32_mmap)
#endif
#ifdef HAVE_MMAP
TEST_FUNC(test_slurp_mmap)
#endif
#ifdef USE_ZLIB
TEST_FUNC(test_slurp_gzip)
#endif
#ifdef USE_BZIP2
TEST_FUNC(test_slurp_bzip2)
#endif
#ifdef USE_LZMA
TEST_FUNC(test_slurp_xz)
#endif
#ifdef USE_ZSTD
TEST_FUNC(test_slurp_zstd)
#endif

TEST_FUNC(test_config_file_defined_values)
TEST_FUNC(test_config_file_undefined_values_in_defined_section)
TEST_FUNC(test_config_file_undefined_section)
TEST_FUNC(test_config_file_obviously_broken_values)
TEST_FUNC(test_config_file_null_default_with_value_set)
TEST_FUNC(test_config_file_null_default_with_value_set_defined_key)
TEST_FUNC(test_config_file_string_boundary_defined_key)
TEST_FUNC(test_config_file_string_boundary_default_value)
TEST_FUNC(test_config_file_string_boundary_zero)
TEST_FUNC(test_config_file_set_string_in_new_section)
TEST_FUNC(test_config_file_set_new_string_in_existing_section)
TEST_FUNC(test_config_file_set_number_in_new_section)
TEST_FUNC(test_config_file_set_new_number_in_existing_section)
TEST_FUNC(test_config_file_set_string_in_null_section)
TEST_FUNC(test_config_file_set_number_in_null_section)
TEST_FUNC(test_config_file_set_string_with_null_key)
TEST_FUNC(test_config_file_set_number_with_null_key)
TEST_FUNC(test_config_file_set_string_with_null_value)
TEST_FUNC(test_config_file_get_string_with_null_value)

TEST_FUNC(test_song_get_pattern_offset_0)
TEST_FUNC(test_song_get_pattern_offset_same_pattern_1)
TEST_FUNC(test_song_get_pattern_offset_same_pattern_n)
TEST_FUNC(test_song_get_pattern_offset_same_pattern_LAST)
TEST_FUNC(test_song_get_pattern_offset_next_pattern_FIRST)
TEST_FUNC(test_song_get_pattern_offset_next_pattern_n)
TEST_FUNC(test_song_get_pattern_offset_next_pattern_LAST)
TEST_FUNC(test_song_get_pattern_offset_more_than_two_patterns)
TEST_FUNC(test_song_get_pattern_offset_from_middle_same_pattern)
TEST_FUNC(test_song_get_pattern_offset_from_middle_next_pattern)
TEST_FUNC(test_song_get_pattern_offset_from_middle_over_two_patterns)
TEST_FUNC(test_song_get_pattern_offset_song_LAST)
TEST_FUNC(test_song_get_pattern_offset_past_end_of_song)

TEST_FUNC(test_float_decode_ieee_32)
TEST_FUNC(test_float_encode_ieee_32)
TEST_FUNC(test_float_decode_ieee_64)
TEST_FUNC(test_float_encode_ieee_64)
TEST_FUNC(test_float_decode_ieee_80)
TEST_FUNC(test_float_encode_ieee_80)

TEST_FUNC(test_mem_xor)
TEST_FUNC(test_minmax_8)
TEST_FUNC(test_minmax_16)
TEST_FUNC(test_minmax_32)

TEST_FUNC(test_disko_mem)

#define TEST_FUNC_BLIT(x) \
	TEST_FUNC(x) \
	TEST_FUNC(x##_overflow)

TEST_FUNC_BLIT(test_video_blit11_1bpp)
TEST_FUNC_BLIT(test_video_blit11_2bpp)
TEST_FUNC_BLIT(test_video_blit11_3bpp)
TEST_FUNC_BLIT(test_video_blit11_4bpp)

TEST_FUNC_BLIT(test_video_blitYY)
TEST_FUNC_BLIT(test_video_blitUV)
TEST_FUNC_BLIT(test_video_blitTV)

#define TEST_FUNC_BLIT_SC_EX(NAME, WIDTH, HEIGHT) \
	TEST_FUNC_BLIT(test_video_blit##NAME##_1bpp_##WIDTH##x##HEIGHT) \
	TEST_FUNC_BLIT(test_video_blit##NAME##_2bpp_##WIDTH##x##HEIGHT) \
	TEST_FUNC_BLIT(test_video_blit##NAME##_3bpp_##WIDTH##x##HEIGHT) \
	TEST_FUNC_BLIT(test_video_blit##NAME##_4bpp_##WIDTH##x##HEIGHT)

#define TEST_FUNC_BLIT_SC(WIDTH, HEIGHT) \
	TEST_FUNC_BLIT_SC_EX(NN, WIDTH, HEIGHT) \
	TEST_FUNC_BLIT_SC_EX(LN, WIDTH, HEIGHT)

TEST_FUNC_BLIT_SC(720, 480)
TEST_FUNC_BLIT_SC(1280, 720)
TEST_FUNC_BLIT_SC(1280, 800)
TEST_FUNC_BLIT_SC(1920, 1080)
TEST_FUNC_BLIT_SC(1920, 1080)

TEST_FUNC_BLIT_SC(1, 1000)
TEST_FUNC_BLIT_SC(1000, 1)

TEST_FUNC_BLIT_SC(70, 2)
TEST_FUNC_BLIT_SC(5, 7)

#undef TEST_FUNC_BLIT
#undef TEST_FUNC_BLIT_SC_EX
#undef TEST_FUNC_BLIT_SC

TEST_FUNC(test_ver_mktime)
TEST_FUNC(test_ver_to_date)
TEST_FUNC(test_ver_parse_schism_version)
TEST_FUNC(test_ver_parse_ctimestamp)
TEST_FUNC(test_ver_parse_cdate)

TEST_FUNC(test_iff_chunk_peek_ex_middle)
TEST_FUNC(test_iff_chunk_peek_ex_end_of_file)
TEST_FUNC(test_iff_chunk_peek_ex_truncated)

TEST_FUNC(test_xpmdata)

TEST_FUNC(test_csf_read_sample_s8m)
TEST_FUNC(test_csf_read_sample_u8m)
TEST_FUNC(test_csf_read_sample_d8m)
TEST_FUNC(test_csf_read_sample_s8si)
TEST_FUNC(test_csf_read_sample_u8si)
TEST_FUNC(test_csf_read_sample_d8si)
TEST_FUNC(test_csf_read_sample_s8ss)
TEST_FUNC(test_csf_read_sample_u8ss)
TEST_FUNC(test_csf_read_sample_d8ss)

TEST_FUNC(test_csf_read_sample_s16lem)
TEST_FUNC(test_csf_read_sample_u16lem)
TEST_FUNC(test_csf_read_sample_d16lem)
TEST_FUNC(test_csf_read_sample_s16lesi)
TEST_FUNC(test_csf_read_sample_u16lesi)
TEST_FUNC(test_csf_read_sample_d16lesi)
TEST_FUNC(test_csf_read_sample_s16less)
TEST_FUNC(test_csf_read_sample_u16less)
TEST_FUNC(test_csf_read_sample_d16less)

TEST_FUNC(test_csf_read_sample_s16bem)
TEST_FUNC(test_csf_read_sample_u16bem)
TEST_FUNC(test_csf_read_sample_d16bem)
TEST_FUNC(test_csf_read_sample_s16besi)
TEST_FUNC(test_csf_read_sample_u16besi)
TEST_FUNC(test_csf_read_sample_d16besi)
TEST_FUNC(test_csf_read_sample_s16bess)
TEST_FUNC(test_csf_read_sample_u16bess)
TEST_FUNC(test_csf_read_sample_d16bess)

TEST_FUNC(test_csf_write_sample_s8m)
TEST_FUNC(test_csf_write_sample_u8m)
TEST_FUNC(test_csf_write_sample_d8m)
TEST_FUNC(test_csf_write_sample_s8si)
TEST_FUNC(test_csf_write_sample_u8si)
TEST_FUNC(test_csf_write_sample_d8si)
TEST_FUNC(test_csf_write_sample_s8ss)
TEST_FUNC(test_csf_write_sample_u8ss)
TEST_FUNC(test_csf_write_sample_d8ss)

TEST_FUNC(test_csf_write_sample_s16lem)
TEST_FUNC(test_csf_write_sample_u16lem)
TEST_FUNC(test_csf_write_sample_d16lem)
TEST_FUNC(test_csf_write_sample_s16lesi)
TEST_FUNC(test_csf_write_sample_u16lesi)
TEST_FUNC(test_csf_write_sample_d16lesi)
TEST_FUNC(test_csf_write_sample_s16less)
TEST_FUNC(test_csf_write_sample_u16less)
TEST_FUNC(test_csf_write_sample_d16less)

TEST_FUNC(test_csf_write_sample_s16bem)
TEST_FUNC(test_csf_write_sample_u16bem)
TEST_FUNC(test_csf_write_sample_d16bem)
TEST_FUNC(test_csf_write_sample_s16besi)
TEST_FUNC(test_csf_write_sample_u16besi)
TEST_FUNC(test_csf_write_sample_d16besi)
TEST_FUNC(test_csf_write_sample_s16bess)
TEST_FUNC(test_csf_write_sample_u16bess)
TEST_FUNC(test_csf_write_sample_d16bess)

TEST_FUNC(test_csf_read_sample_s24lem)
TEST_FUNC(test_csf_read_sample_u24lem)
TEST_FUNC(test_csf_read_sample_s24lesi)
TEST_FUNC(test_csf_read_sample_u24lesi)
TEST_FUNC(test_csf_read_sample_s24lem_zero)

TEST_FUNC(test_csf_read_sample_s24bem)
TEST_FUNC(test_csf_read_sample_u24bem)
TEST_FUNC(test_csf_read_sample_s24besi)
TEST_FUNC(test_csf_read_sample_u24besi)

TEST_FUNC(test_csf_read_sample_s32lem)
TEST_FUNC(test_csf_read_sample_u32lem)
TEST_FUNC(test_csf_read_sample_s32lesi)
TEST_FUNC(test_csf_read_sample_u32lesi)

TEST_FUNC(test_csf_read_sample_s32bem)
TEST_FUNC(test_csf_read_sample_u32bem)
TEST_FUNC(test_csf_read_sample_s32besi)
TEST_FUNC(test_csf_read_sample_u32besi)

TEST_FUNC(test_csf_read_sample_f32bem)
TEST_FUNC(test_csf_read_sample_f32besi)
TEST_FUNC(test_csf_read_sample_f32bess)
TEST_FUNC(test_csf_read_sample_f32lem)
TEST_FUNC(test_csf_read_sample_f32lesi)
TEST_FUNC(test_csf_read_sample_f32less)

TEST_FUNC(test_csf_read_sample_f64bem)
TEST_FUNC(test_csf_read_sample_f64besi)
TEST_FUNC(test_csf_read_sample_f64bess)

TEST_FUNC(test_csf_read_sample_it214_8m)
TEST_FUNC(test_csf_read_sample_it215_8m)
TEST_FUNC(test_csf_read_sample_it214_8ss)
TEST_FUNC(test_csf_read_sample_it215_8ss)
TEST_FUNC(test_csf_read_sample_it214_16m)
TEST_FUNC(test_csf_read_sample_it215_16m)
TEST_FUNC(test_csf_read_sample_it214_16ss)
TEST_FUNC(test_csf_read_sample_it215_16ss)
TEST_FUNC(test_csf_read_sample_ptm)
TEST_FUNC(test_csf_read_sample_mdl_8m)
TEST_FUNC(test_csf_read_sample_mdl_16m)

#undef TEST_FUNC