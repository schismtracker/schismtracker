dnl Process this file with autoconf to produce a configure script.

dnl Schism Tracker - a cross-platform Impulse Tracker clone
dnl copyright (c) 2003-2005 Storlek <storlek@rigelseven.com>
dnl copyright (c) 2005-2008 Mrs. Brisby <mrs.brisby@nimh.org>
dnl copyright (c) 2009 Storlek & Mrs. Brisby
dnl copyright (c) 2010-2012 Storlek
dnl URL: http://schismtracker.org/
dnl
dnl This program is free software; you can redistribute it and/or modify
dnl it under the terms of the GNU General Public License as published by
dnl the Free Software Foundation; either version 2 of the License, or
dnl (at your option) any later version.
dnl
dnl This program is distributed in the hope that it will be useful,
dnl but WITHOUT ANY WARRANTY; without even the implied warranty of
dnl MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
dnl GNU General Public License for more details.
dnl
dnl You should have received a copy of the GNU General Public License
dnl along with this program; if not, write to the Free Software
dnl Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

dnl PACKAGE_VERSION will be either "" if not using git, or date of the last git commit in the form YYYYMMDD
m4_define([last_git_commit], patsubst(m4_esyscmd([git log -n 1 --date=short --format=format:%cd]), [[^0-9]]))
AC_INIT([schismtracker],[last_git_commit])

last_commit_date="last_git_commit"

AC_CONFIG_SRCDIR([schism/main.c])

AM_INIT_AUTOMAKE([-Wall subdir-objects])
AC_CONFIG_HEADERS([build-config.h])

AC_CANONICAL_BUILD

dnl prevent config.sub error when building for xbox
dnl this is a stupid hack and is entirely unsupported
dnl things might break
case "$host" in
*-*-xbox*)
	host_os="xbox"
	;;
*)
	AC_CANONICAL_HOST
	;;
esac

if test "x$last_commit_date" = "x"; then
	AC_DEFINE([EMPTY_VERSION], [1], [Empty version number (okay if you don't have Git)])
	echo "*** empty version"
fi

dnl -----------------------------------------------------------------------

AC_ARG_ENABLE(extra-opt,
	AS_HELP_STRING([--enable-extra-opt], [Add extra, system-dependent optimizations (do not use this together with debug or even profiling)]),
	ADD_OPT=$enableval,
	ADD_OPT=no)

AC_ARG_ENABLE(all-warnings,
	AS_HELP_STRING([--enable-all-warnings], [Enable ridiculous compiler warnings]),
	ADD_WARN=$enableval,
	ADD_WARN=no)

AC_ARG_ENABLE(debug,
	AS_HELP_STRING([--enable-debug], [Enable debug flags]),
	ADD_DEBUG=$enableval,
	ADD_DEBUG=no)

AC_ARG_ENABLE(profiling,
	AS_HELP_STRING([--enable-profiling], [Enable profiling flags (slows things down), debugging (--enable-debug) is also enabled by this]),
	ADD_PROFILING=$enableval,
	ADD_PROFILING=no)

AC_ARG_ENABLE(ludicrous-mode,
	AS_HELP_STRING([--enable-ludicrous-mode], [Enable all warnings, and treat as errors]),
	ADD_LUDICROUS=$enableval,
	ADD_LUDICROUS=no)

AC_ARG_ENABLE(fortify-source,
	AS_HELP_STRING([--enable-fortify-source], [Build with FORTIFY_SOURCE]),
	ADD_FORTIFY=$enableval,
	ADD_FORTIFY=check)

AC_ARG_ENABLE(flac-linking,
	AS_HELP_STRING([--enable-flac-linking], [Link to FLAC rather than loading at runtime @<:default=check@:>@]),
	FLAC_LINKING=$enableval,
	FLAC_LINKING=check)

AC_ARG_ENABLE(jack-linking,
	AS_HELP_STRING([--enable-jack-linking], [Link to JACK rather than loading at runtime @<:default=check@:>@]),
	JACK_LINKING=$enableval,
	JACK_LINKING=check)

AC_ARG_ENABLE(alsa-linking,
	AS_HELP_STRING([--enable-alsa-linking], [Link to ALSA rather than loading at runtime @<:default=check@:>@]),
	ALSA_LINKING=$enableval,
	ALSA_LINKING=check)

AC_ARG_ENABLE(gstreamer-linking,
	AS_HELP_STRING([--enable-gstreamer-linking], [Link to GStreamer rather than loading at runtime @<:default=check@:>@]),
	GSTREAMER_LINKING=$enableval,
	GSTREAMER_LINKING=check)

AC_ARG_ENABLE(force-wii,
	AS_HELP_STRING([--enable-force-wii], [Force target the Wii]),
	FORCE_WII=$enableval,
	FORCE_WII=no)

AC_ARG_ENABLE(force-wiiu,
	AS_HELP_STRING([--enable-force-wiiu], [Force target the Wii U]),
	FORCE_WIIU=$enableval,
	FORCE_WIIU=no)

AC_ARG_ENABLE(opl2,
	AS_HELP_STRING([--enable-opl2], [Use OPL2 instead of OPL3]),
	USE_OPL2=$enableval,
	USE_OPL2=no)

AC_ARG_WITH([utf8proc],
	[AS_HELP_STRING([--with-utf8proc],[Use utf8proc for Unicode processing @<:@default=check@:>@])],
	[],
	[with_utf8proc=check])

AC_ARG_WITH([icu],
	[AS_HELP_STRING([--with-icu],[Use ICU for Unicode processing @<:@default=check@:>@])],
	[],
	[with_icu=check])

AC_ARG_WITH([flac],
	[AS_HELP_STRING([--with-flac],[Build with FLAC support @<:@default=check@:>@])],
	[],
	[with_flac=check])

AC_ARG_WITH([jack],
	[AS_HELP_STRING([--with-jack],[Build with JACK support @<:@default=check@:>@])],
	[],
	[with_jack=check])

AC_ARG_WITH([alsa],
	[AS_HELP_STRING([--with-alsa],[Build with ALSA support @<:@default=check@:>@])],
	[],
	[with_alsa=check])

AC_ARG_WITH([mediafoundation],
	[AS_HELP_STRING([--with-mediafoundation],[Build with Microsoft Media Foundation support @<:@default=check@:>@])],
	[],
	[with_mediafoundation=check])

AC_ARG_WITH([gstreamer],
	[AS_HELP_STRING([--with-gstreamer],[Build with GStreamer support @<:@default=check@>@])],
	[],
	[with_gstreamer=check])

AC_ARG_WITH([sdl12],
	[AS_HELP_STRING([--with-sdl12],[Build with SDL 1.2 backend @<:@default=check@:>@])],
	[],
	[with_sdl12=check])

AC_ARG_WITH([sdl2],
	[AS_HELP_STRING([--with-sdl2],[Build with SDL 2 backend @<:@default=check@:>@])],
	[],
	[with_sdl2=check])

AC_ARG_WITH([sdl3],
	[AS_HELP_STRING([--with-sdl3],[Build with SDL 3 backend @<:@default=check@:>@])],
	[],
	[with_sdl3=check])

AC_ARG_WITH([zlib],
	[AS_HELP_STRING([--with-zlib],[Build with zlib decompression support @<:@default=check@:>@])],
	[],
	[with_zlib=check])

AC_ARG_WITH([bzip2],
	[AS_HELP_STRING([--with-bzip2],[Build with bzip2 decompression support @<:@default=check@:>@])],
	[],
	[with_bzip2=check])

AC_ARG_WITH([lzma],
	[AS_HELP_STRING([--with-lzma],[Build with liblzma (xz) decompression support @<:@default=check@:>@])],
	[],
	[with_lzma=check])

AC_ARG_WITH([zstd],
	[AS_HELP_STRING([--with-zstd],[Build with zstd decompression support @<:@default=check@:>@])],
	[],
	[with_zstd=check])

AC_ARG_WITH([avformat],
	[AS_HELP_STRING([--with-avformat],[Build with libavformat support @<:default=check@:>@])],
	[],
	[with_avformat=check])

AC_ARG_ENABLE(sdl12-linking,
	AS_HELP_STRING([--enable-sdl12-linking], [Link to SDL 1.2 rather than loading at runtime @<:default=check@:>@]),
	SDL12_LINKING=$enableval,
	SDL12_LINKING=check)

AC_ARG_ENABLE(sdl2-linking,
	AS_HELP_STRING([--enable-sdl2-linking], [Link to SDL 2 rather than loading at runtime @<:default=check@:>@]),
	SDL2_LINKING=$enableval,
	SDL2_LINKING=check)

AC_ARG_ENABLE(sdl3-linking,
	AS_HELP_STRING([--enable-sdl3-linking], [Link to SDL 3 rather than loading at runtime @<:default=check@:>@]),
	SDL3_LINKING=$enableval,
	SDL3_LINKING=check)

AC_ARG_ENABLE(x11-linking,
	AS_HELP_STRING([--enable-x11-linking], [Link to X11 rather than loading at runtime @<:default=check@:>@]),
	X11_LINKING=$enableval,
	X11_LINKING=check)

AC_ARG_ENABLE(avformat-linking,
	AS_HELP_STRING([--enable-avformat-linking], [Link to libavformat rather than loading at runtime @<:default=check@:>@]),
	AVFORMAT_LINKING=$enableval,
	AVFORMAT_LINKING=check)

AC_ARG_ENABLE(zlib-linking,
	AS_HELP_STRING([--enable-zlib-linking], [Link to zlib rather than loading at runtime @<:default=check@:>@]),
	ZLIB_LINKING=$enableval,
	ZLIB_LINKING=check)

AC_ARG_ENABLE(bzip2-linking,
	AS_HELP_STRING([--enable-bzip2-linking], [Link to bzip2 rather than loading at runtime @<:default=check@:>@]),
	BZIP2_LINKING=$enableval,
	BZIP2_LINKING=check)

AC_ARG_ENABLE(lzma-linking,
	AS_HELP_STRING([--enable-lzma-linking], [Link to liblzma rather than loading at runtime @<:default=check@:>@]),
	LZMA_LINKING=$enableval,
	LZMA_LINKING=check)

AC_ARG_ENABLE(zstd-linking,
	AS_HELP_STRING([--enable-zstd-linking], [Link to zstd rather than loading at runtime @<:default=check@:>@]),
	ZSTD_LINKING=$enableval,
	ZSTD_LINKING=check)

dnl We disable the tests by default. This is primarily to aid package maintainers,
dnl who would be surprised to find a whole new binary :)
AC_ARG_ENABLE(tests,
	AS_HELP_STRING([--enable-tests], [Build the test suite as 'schismtrackertest' @<:default=no@:>@]),
	BUILD_TESTS=$enableval,
	BUILD_TESTS=no)

AC_ARG_ENABLE(threads,
	AS_HELP_STRING([--enable-threads], [Use multithreading]),
	THREADS=$enableval,
	THREADS=yes)

dnl These are used in the Win32 build so that we can intermix mingw32 and mingw-w64 parts.
dnl This is really a hack, and it would be nicer if we could avoid this, but unfortunately
dnl there is no real windows toolchain available that allows to target super old windows
dnl while also supporting new windows as well.
dnl
dnl We could also just declare all of what we need inside of the file itself, since we're
dnl essentially already doing that already by dynamically loading. Oh well. For now this
dnl will do, and I'll curse at myself when it breaks :)
AC_ARG_VAR([MEDIAFOUNDATION_CFLAGS], [Extra compiler flags to use when compiling Media Foundation support.])
AC_ARG_VAR([MEDIAFOUNDATION_LIBS], [Extra linker flags to use when compiling Media Foundation support.])

AC_ARG_VAR([DSOUND_CFLAGS], [Extra compiler flags to use when compiling DirectSound support.])
AC_ARG_VAR([DSOUND_LIBS], [Extra linker flags to use when compiling DirectSound support.])

dnl ------------------------------------------------------------------------

dnl Check for standard programs
AC_PROG_CC

dnl DEPRECATED in 2.70 - re-added so old autoconf versions don't screw up and
dnl neglect to put the compiler in C99 mode
AC_PROG_CC_C99

if test "x$ac_cv_prog_cc_c11" = "xno" && test "x$ac_cv_prog_cc_c99" = "xno"; then
	AC_MSG_WARN([*** Failed to find a proper C99/C11 compiler])
fi
AM_PROG_CC_C_O
AC_PROG_CPP
AC_PROG_INSTALL
AC_PROG_LN_S
AC_PROG_MKDIR_P
AC_PROG_FGREP
AC_PROG_SED
AC_CHECK_TOOL([OBJDUMP], [objdump])
AC_CHECK_PROGS([SORT], [gsort sort], [false])
AS_IF([! "$SORT" -V </dev/null >/dev/null], [AC_MSG_WARN([sort(1) that supports the -V option is required to find dynamic libraries])])

dnl do we have Git
AC_CHECK_PROG([GIT], [git])
AC_SUBST(GIT)
AM_CONDITIONAL([HAVE_GIT], [test "x$GIT" != "x"])

dnl Windows poop
AC_CHECK_TOOL([WINDRES], [windres])
AC_SUBST(WINDRES)
AM_CONDITIONAL([HAVE_WINDRES], [test "x$WINDRES" != "x"])

dnl Necessary for building the internal help.
AC_CHECK_TOOL([PERL], [perl])
AC_SUBST([PERL])
AM_CONDITIONAL([HAVE_PERL], [test "x$PERL" != "x"])

dnl We're using C
AC_LANG([C])

dnl check endianness
AC_C_BIGENDIAN

dnl hijacked from libtool
LIBM=
case $host in
*-*-beos* | *-*-cegcc* | *-*-cygwin* | *-*-haiku* | *-*-mingw* | *-*-pw32* | *-*-darwin*)
	# These system don't have libm, or don't need it
	;;
*-ncr-sysv4.3*)
	AC_CHECK_LIB(mw, _mwvalidcheckl, LIBM=-lmw)
	AC_CHECK_LIB(m, cos, LIBM="$LIBM -lm")
	;;
*)
	AC_CHECK_LIB(m, cos, LIBM=-lm)
	;;
esac
AC_SUBST([LIBM])

dnl PKG_CHECK_MODULES will abort if pkg-config is not found.
dnl This is relatively new behavior; what I've decided to do
dnl is to set PKG_CONFIG to false on failure, warn the user,
dnl and handle PKG_CHECK_MODULES failing when the time comes.
dnl
dnl This allows users to install schism from source without
dnl having to use pkg-config at all by specifying all of the
dnl needed cflags and libs manually (which is also what we do
dnl in many of our builds, since pkg-config is mostly a Unix-y
dnl thing)
PKG_PROG_PKG_CONFIG([0.9.0], [
	PKG_CONFIG=false
	AC_MSG_WARN([*** Failed to find pkg-config. Some dependencies may not be found even if installed.])
])

dnl Unicode crap

AM_CONDITIONAL([USE_UTF8PROC], [false])
AM_CONDITIONAL([USE_ICU], [false])

if test "x$with_utf8proc" = "xyes" && test "x$with_icu" = "xyes"; then
	AC_MSG_ERROR([*** Only one Unicode library can be enabled at a time])
fi

if test "x$with_utf8proc" = "xyes" || (test "x$with_utf8proc" = "xcheck" && ! test "x$with_icu" = "xyes"); then
	PKG_CHECK_MODULES([UTF8PROC], [libutf8proc], [utf8proc_found=yes], [utf8proc_found=no])
fi

if test "x$with_icu" = "xyes" || (test "x$with_icu" = "xcheck" && ! test "x$with_utf8proc" = "xyes"); then
	PKG_CHECK_MODULES([ICU], [icu-uc], [icu_found=yes], [icu_found=no])
fi

if test "x$utf8proc_found" = "xyes"; then
	AC_SUBST([UTF8PROC_CFLAGS])
	AC_SUBST([UTF8PROC_LIBS])
	AM_CONDITIONAL([USE_UTF8PROC], [true])
	AC_DEFINE([USE_UTF8PROC], [1], [ ])
elif test "x$icu_found" = "xyes"; then
	AC_SUBST([ICU_CFLAGS])
	AC_SUBST([ICU_LIBS])
	AM_CONDITIONAL([USE_ICU], [true])
	AC_DEFINE([USE_ICU], [1], [ ])
else
	AC_MSG_ERROR([*** Failed to find a suitable Unicode processing library])
fi

dnl Functions
AC_CHECK_FUNCS(alloca strchr memmove strerror strtol strcasecmp strncasecmp strverscmp stricmp strnicmp _stricmp _strnicmp strcasestr asprintf vasprintf snprintf vsnprintf memcmp nice setenv unsetenv dup fnmatch mkstemp localtime_r umask execl posix_spawn fork waitid waitpid nanosleep usleep access getopt_long fdopen tzset putenv chmod posix_spawn_file_actions_addchdir posix_spawn_file_actions_addchdir_np sysconf mprotect)
AM_CONDITIONAL([NEED_ASPRINTF], [test "x$ac_cv_func_asprintf" = "xno"])
AM_CONDITIONAL([NEED_VASPRINTF], [test "x$ac_cv_func_vasprintf" = "xno"])
AM_CONDITIONAL([NEED_SNPRINTF], [test "x$ac_cv_func_snprintf" = "xno"])
AM_CONDITIONAL([NEED_VSNPRINTF], [test "x$ac_cv_func_vsnprintf" = "xno"])
AM_CONDITIONAL([NEED_MEMCMP], [test "x$ac_cv_func_memcmp" = "xno"])
AM_CONDITIONAL([NEED_MKSTEMP], [test "x$ac_cv_func_mkstemp" = "xno"])
AM_CONDITIONAL([NEED_LOCALTIME_R], [test "x$ac_cv_func_localtime_r" = "xno"])
AM_CONDITIONAL([NEED_SETENV], [test "x$ac_cv_func_setenv" = "xno"])
AM_CONDITIONAL([NEED_UNSETENV], [test "x$ac_cv_func_unsetenv" = "xno"])
AM_CONDITIONAL([NEED_GETOPT], [test "x$ac_cv_func_getopt_long" = "xno"])

dnl Headers, typedef crap, et al.
AC_CHECK_HEADERS(assert.h alloca.h dirent.h limits.h signal.h unistd.h sys/param.h sys/ioctl.h sys/socket.h sys/soundcard.h poll.h sys/poll.h linux/fb.h sys/kd.h stdint.h inttypes.h tgmath.h sys/types.h sal.h stdbit.h)

AM_CONDITIONAL([USE_OSS], [false])
if test "x$ac_cv_header_sys_soundcard_h" = "xyes"; then
	AM_CONDITIONAL([USE_OSS], [true])
	AC_DEFINE([USE_OSS], [1], [Open Sound System MIDI support])
fi

AC_CHECK_FUNC([mmap], [have_mmap=yes], [have_mmap=no])
AC_CHECK_HEADER([sys/mman.h], [have_sys_mman_h=yes], [have_sys_mman_h=no])

AM_CONDITIONAL([USE_MMAP], [false])
if test "x$have_mmap" = "xyes" && test "x$have_sys_mman_h" = "xyes"; then
	AM_CONDITIONAL([USE_MMAP], [true])
	AC_DEFINE([HAVE_MMAP], [1], [Have mmap system call])
fi

AC_C_CONST
AC_C_INLINE
AC_TYPE_INT8_T
AC_TYPE_INT16_T
AC_TYPE_INT32_T
AC_TYPE_INT64_T
AC_TYPE_INTMAX_T
AC_TYPE_INTPTR_T
AC_TYPE_UINT8_T
AC_TYPE_UINT16_T
AC_TYPE_UINT32_T
AC_TYPE_UINT64_T
AC_TYPE_UINTMAX_T
AC_TYPE_UINTPTR_T
AC_TYPE_OFF_T
AC_TYPE_SIZE_T
AC_TYPE_MODE_T
AC_TYPE_SSIZE_T
AC_STRUCT_TM
AC_STRUCT_ST_BLKSIZE

dnl need size of void pointer
AC_CHECK_SIZEOF([void *])

dnl --------------------------------------------------------------------------
dnl XBOX doesn't have this.

dnl this is a POSIX thing.
AC_CHECK_TYPE([struct stat], [have_stat=yes], [have_stat=no], [#include <sys/stat.h>])

if test "x$have_stat" = "xyes"; then
	AC_DEFINE([HAVE_STAT], [1], [ ])
fi

dnl --------------------------------------------------------------------------
dnl Some weird, backwards platforms do not understand "%zu", so we have to
dnl map it to something that will probably work everywhere.

AC_CHECK_SIZEOF([size_t])
AC_MSG_CHECKING([for size_t format specifier])

# SCHISM_CHECK_SPECIFIER(OUTPUT, SPECIFIER, TYPE)
# -----------------------------------------------
AC_DEFUN([SCHISM_CHECK_SPECIFIER], [
	old_CFLAGS="$CFLAGS"
	CFLAGS="$old_CFLAGS -Werror=format"

	AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
		#include <stdio.h>

		int main(void) { printf("%$2u\n", ($3)1); return 0; }
	]])], [$1=$2], [:])

	CFLAGS="$old_CFLAGS"
])

dnl Do an initial test to make sure -Werror fails on an
dnl invalid type
test_werror_format=
SCHISM_CHECK_SPECIFIER([test_werror_format], [ll], [unsigned int])

size_t_specifier=
if test "x$test_werror_format" = "x"; then
	dnl unsigned int
	SCHISM_CHECK_SPECIFIER([size_t_specifier], [], [size_t])
	dnl unsigned long
	SCHISM_CHECK_SPECIFIER([size_t_specifier], [l], [size_t])
	dnl unsigned long long
	SCHISM_CHECK_SPECIFIER([size_t_specifier], [ll], [size_t])
fi

if test "x$size_t_specifier" = "x"; then
	# guess
	if test "x$ac_cv_sizeof_size_t" = "x1"; then
		AC_MSG_RESULT([PRIu8])
		AC_DEFINE([PRIuSZ], [PRIu8], [ ])
		AC_DEFINE([PRIxSZ], [PRIx8], [ ])
		AC_DEFINE([PRIXSZ], [PRIX8], [ ])
	elif test "x$ac_cv_sizeof_size_t" = "x2"; then
		AC_MSG_RESULT([PRIu16])
		AC_DEFINE([PRIuSZ], [PRIu16], [ ])
		AC_DEFINE([PRIxSZ], [PRIx16], [ ])
		AC_DEFINE([PRIXSZ], [PRIX16], [ ])
	elif test "x$ac_cv_sizeof_size_t" = "x4"; then
		AC_MSG_RESULT([PRIu32])
		AC_DEFINE([PRIuSZ], [PRIu32], [ ])
		AC_DEFINE([PRIxSZ], [PRIx32], [ ])
		AC_DEFINE([PRIXSZ], [PRIX32], [ ])
	elif test "x$ac_cv_sizeof_size_t" = "x8"; then
		AC_MSG_RESULT([PRIu64])
		AC_DEFINE([PRIuSZ], [PRIu64], [ ])
		AC_DEFINE([PRIxSZ], [PRIx64], [ ])
		AC_DEFINE([PRIXSZ], [PRIX64], [ ])
	else
		AC_MSG_RESULT([zu])
		AC_DEFINE([PRIuSZ], ["zu"], [ ])
		AC_DEFINE([PRIxSZ], ["zx"], [ ])
		AC_DEFINE([PRIXSZ], ["zX"], [ ])
	fi
else
	AC_MSG_RESULT([$size_t_specifier])

	AC_DEFINE_UNQUOTED([PRIuSZ], ["${size_t_specifier}u"])
	AC_DEFINE_UNQUOTED([PRIxSZ], ["${size_t_specifier}x"])
	AC_DEFINE_UNQUOTED([PRIXSZ], ["${size_t_specifier}X"])
fi

dnl -----------------------------------------------------------------------
dnl Retrieve size of floating point numbers. This is later used to bypass
dnl binary decoding of IEEE numbers in ieee-float.c

AC_CHECK_SIZEOF([float])
AC_CHECK_SIZEOF([double])
AC_CHECK_SIZEOF([long double])

# SCHISM_CHECK_C23_FLOAT(SUFFIX)
# ------------------------------
AC_DEFUN([SCHISM_CHECK_C23_FLOAT], [
	AC_COMPILE_IFELSE(
		[AC_LANG_PROGRAM(
			[[
				#include <stdio.h>
				static const _Float$1 x = 1.0f$1;
			]],
			[[
				printf("%f\n", (double)x);
			]]
		)],
		[AC_CHECK_SIZEOF(_Float$1)],
		[] dnl nothing
	)
])

dnl Added with C23
SCHISM_CHECK_C23_FLOAT([32])
SCHISM_CHECK_C23_FLOAT([64])
SCHISM_CHECK_C23_FLOAT([64x])

dnl GNU-C specific floating point extensions
AC_CHECK_SIZEOF([__float80])

dnl -----------------------------------------------------------------------

dnl Platform-specific behavior
AC_MSG_CHECKING([host platform])
use_macosx=no
use_macos=no
use_win32=no
use_os2=no
use_wii=no
use_wiiu=no
use_network=no
use_controller=no
use_xbox=no
use_sawa=no
posix_fseek=unknown

have_loadso=no

case "$host_os" in
darwin*)
	AC_MSG_RESULT([found Darwin host])

	use_macosx=yes
	posix_fseek=yes
	AC_DEFINE([SCHISM_MACOSX], [1], [Mac OS X])
	;;
macos*)
	# Retro68 toolchain
	AC_MSG_RESULT([found Classic Mac OS host])

	use_macos=yes
	AC_DEFINE([SCHISM_MACOS], [1], [Classic Mac OS])

	EXEEXT=.xcoff

	AC_PATH_PROG([REZ], [Rez])
	if test "x$REZ" = "x"; then
		AC_MSG_ERROR([*** Couldn't find Rez])
	fi

	AC_PATH_PROG([MAKE_PEF], [MakePEF])
	if test "x$MAKE_PEF" = "x"; then
		AC_MSG_ERROR([*** Couldn't find MakePEF])
	fi

	posix_fseek=no
	;;
os2*)
	AC_MSG_RESULT([found OS/2 host])

	have_loadso=yes
	use_os2=yes

	AC_DEFINE([SCHISM_OS2], [1], [OS/2])
	;;
cygwin*|mingw*)
	AC_MSG_RESULT([found Windows host])
	WIN32_LIBS="-lwinmm"

	AC_CHECK_HEADERS([winsock.h winsock2.h])
	if test "x$ac_cv_header_winsock_h" = "xyes"; then
		AC_SUBST([NETWORK_LIBS], [-lwsock32])
		AC_DEFINE([USE_NETWORK], [1], [Networking])
		use_network=yes
	elif test "x$ac_cv_header_winsock2_h" = "xyes"; then
		AC_SUBST([NETWORK_LIBS], [-lws2_32])
		AC_DEFINE([USE_NETWORK], [1], [Networking])
		use_network=yes
	else
		AC_MSG_ERROR([*** Couldn't find winsock (how)])
	fi

	have_loadso=yes

	use_win32=yes
	posix_fseek=yes
	AC_DEFINE([SCHISM_WIN32], [1], [Windows])
	;;
xbox*)
	AC_MSG_RESULT([found XBOX host])
	dnl For all intents and purposes, the Xbox is a completely different
	dnl operating system to Windows, with a similar (but not identical)
	dnl API.
	dnl For now, I'm assuming anyone building this is probably using
	dnl nxdk. Really, I don't care to support ancient MSVC. clang
	dnl is a much easier target for schism to reach. :)

	dnl I highly doubt xbox has winsocks.

	use_xbox=yes
	dnl posix_fseek=yes
	use_controller=yes
	AC_DEFINE([SCHISM_XBOX], [1], [Original Xbox])
	;;
*)
	AC_MSG_RESULT([need to do more checks])

	dnl now check for other stuff
	saved_LIBS="$LIBS"
	AC_CHECK_LIB([ogc], [IOS_ReloadIOS], [libogc_found=yes], [libogc_found=no], [-mrvl -L${DEVKITPRO}/libogc/lib/wii])
	AC_CHECK_LIB([wut], [OSDynLoad_Acquire], [libwut_found=yes], [libwut_found=no], [-L${DEVKITPRO}/wut/lib])
	LIBS="$saved_LIBS"

	which=none

	if test "x$FORCE_WIIU" = "xyes"; then
		which=wiiu
	elif test "x$FORCE_WII" = "xyes"; then
		which=wii
	elif test "x$libogc_found" = "xyes"; then
		which=wii
	elif test "x$libwut_found" = "xyes"; then
		which=wiiu
	fi

	if test "x$which" = "xwii"; then
		WII_CPPFLAGS="-I${DEVKITPRO}/libogc/include -I${DEVKITPPC}/powerpc-eabi/include"
		WII_LDFLAGS="-L${DEVKITPRO}/libogc/lib/wii -L${DEVKITPPC}/powerpc-eabi/lib"
		WII_LIBS="-lfat -logc"
		AC_SUBST([WII_CPPFLAGS])
		AC_SUBST([WII_LDFLAGS])
		AC_SUBST([WII_LIBS])

		EXEEXT=.elf
		AC_SUBST([EXEEXT])

		use_wii=yes
		use_controller=yes
		AC_DEFINE([SCHISM_WII], [1], [Wii])
		posix_fseek=yes
	elif test "x$which" = "xwiiu"; then
		WIIU_CPPFLAGS="-I${DEVKITPRO}/wut/include -I${DEVKITPPC}/powerpc-eabi/include"
		WIIU_LDFLAGS="-lwut -T${DEVKITPRO}/wut/share/wut.ld -Wl,--gc-sections -Wl,--emit-relocs -Wl,--no-eh-frame-hdr -z nocopyreloc -L${DEVKITPRO}/wut/lib -L${DEVKITPPC}/powerpc-eabi/lib"
		AC_SUBST([WIIU_CPPFLAGS])
		AC_SUBST([WIIU_LDFLAGS])

		AC_PATH_PROG([WUHBTOOL], [wuhbtool])
		if test "x$WUHBTOOL" = "x"; then
			AC_MSG_ERROR([*** Couldn't find wuhbtool])
		fi

		AC_PATH_PROG([ELF2RPL],  [elf2rpl])
		if test "x$ELF2RPL" = "x"; then
			AC_MSG_ERROR([*** Couldn't find elf2rpl])
		fi

		AC_SUBST([WUHBTOOL])
		AC_SUBST([ELF2RPL])

		EXEEXT=.elf
		AC_SUBST([EXEEXT])

		use_wiiu=yes
		use_controller=yes
		AC_DEFINE([SCHISM_WIIU], [1], [Wii U])
		posix_fseek=yes
	fi

	dnl Networking...

	saved_LIBS="$LIBS"
	AC_SEARCH_LIBS([socket], [socket network])
	LIBS="$saved_LIBS"

	if test "x$ac_cv_search_socket" = "xno"; then
		AC_MSG_WARN([*** Couldn't find a proper sockets library])
	elif test "x$ac_cv_search_socket" = "xnone required"; then
		if test "x$ac_cv_header_sys_socket_h" = "xyes"; then
			dnl free networking
			AC_DEFINE([USE_NETWORK], [1], [Networking])
			use_network=yes
		else
			use_network=no
		fi
	else
		AC_SUBST([NETWORK_LIBS], [$ac_cv_search_socket])
		AC_DEFINE([USE_NETWORK], [1], [Networking])
		use_network=yes
	fi

	;;
esac

dnl Libs
AC_SEARCH_LIBS([dlopen], [dl], [
	AC_DEFINE([HAVE_LIBDL], [1], [ ])
	have_loadso=yes
], [])

AM_CONDITIONAL([USE_SAWA], [false])
if test "x$use_win32" = "xyes"; then
	dnl check if we can compile __fastcall functions from C.
	dnl if we can, then sawa will work
	AC_COMPILE_IFELSE(
		[AC_LANG_SOURCE(
			[[extern int (*__fastcall f)(void *This);]],
		)],
		[use_sawa=yes],
		[]
	)

	if test "x$use_sawa" = "xyes"; then
		AC_DEFINE([USE_SAWA], [1], [Compile sawa support])
	fi
elif test "x$use_macos" = "xyes"; then
	AC_DEFINE([USE_SAWA], [1], [Compile sawa support])
fi

if test "x$use_macosx" = "xyes"; then
	AC_PROG_OBJC

	dnl stupid hax to allow C99 and C11 compilation
	dnl TODO this should try both C11 and C99 in that
	dnl order since the objective c compiler may be
	dnl older or newer than the c compiler
	old_OBJC="$OBJC"
	if test "x$ac_cv_prog_cc_c11" != "xno"; then
		OBJC="$OBJC $ac_cv_prog_cc_c11"
	elif test "x$ac_cv_prog_cc_c99" != "xno"; then
		OBJC="$OBJC $ac_cv_prog_cc_c99"
	fi

	AC_LANG_PUSH([Objective C])
	AC_COMPILE_IFELSE(
		[AC_LANG_PROGRAM([[]], [[return 0;]])],
		[objc_hax_works=yes],
		[objc_hax_works=no])
	AC_LANG_POP([Objective C])

	dnl whatever, punt
	if test "x$objc_hax_works" = "xno"; then
		OBJC = "$old_OBJC"
	fi
else
	dnl stupid hack to make Objective-C optional
	AM_CONDITIONAL([am__fastdepOBJC], [false])
	OBJC="$CC"
fi

AM_CONDITIONAL([USE_WIN32], [test "x$use_win32" = "xyes"])
AM_CONDITIONAL([USE_WII], [test "x$use_wii" = "xyes"])
AM_CONDITIONAL([USE_WIIU], [test "x$use_wiiu" = "xyes"])
AM_CONDITIONAL([USE_CONTROLLER], [test "x$use_controller" = "xyes"])
AM_CONDITIONAL([USE_MACOSX], [test "x$use_macosx" = "xyes"])
AM_CONDITIONAL([USE_MACOS], [test "x$use_macos" = "xyes"])
AM_CONDITIONAL([USE_OS2], [test "x$use_os2" = "xyes"])
AM_CONDITIONAL([am__fastdepOBJC], [test "x$use_macosx" = "xyes"])
AM_CONDITIONAL([USE_NETWORK], [test "x$use_network" = "xyes"])
AM_CONDITIONAL([USE_XBOX], [test "x$use_xbox" = "xyes"])
AM_CONDITIONAL([USE_SAWA], [test "x$use_sawa" = "xyes"])

if test "x$use_controller" = "xyes"; then
	AC_DEFINE([SCHISM_CONTROLLER], [1], [Enable game controller support])
fi

if test "x$THREADS" = "xyes"; then
	if test "x$use_os2" = "xyes"; then
		dnl FIXME -- I'm not sure why this is the case, but it regressed
		dnl shortly after 20250825 was released. Disabling threads entirely
		dnl fixes it, so it's likely a bug somewhere that's specific to
		dnl threads.

		AC_MSG_WARN([*** Sorry, threads are bugged here])
	else
		AC_DEFINE([USE_THREADS], [1], [Use multithreading])
	fi
fi

AM_CONDITIONAL([USE_THREADS], [test "x$THREADS" = "xyes"])

dnl ------------------------------------------------------------------------

AC_MSG_CHECKING([for arithmetic right shift])
AC_COMPILE_IFELSE([AC_LANG_SOURCE([[int xxx[((-1 >> 1) == -1) ? 1 : -1];]])],
	[have_arithmetic_rshift=yes],
	[have_arithmetic_rshift=no])
AC_MSG_RESULT([$have_arithmetic_rshift])
if test "x$have_arithmetic_rshift" = "xyes"; then
	AC_DEFINE([HAVE_ARITHMETIC_RSHIFT], [1], [ ])
fi

AC_MSG_CHECKING([for C99 VLA support])
AC_COMPILE_IFELSE([AC_LANG_SOURCE([[void s(unsigned int x) { char y[x]; }]])],
	[have_c99_vlas=yes],
	[have_c99_vlas=no])
AC_MSG_RESULT($have_c99_vlas)
if test "x$have_c99_vlas" = "xyes"; then
	AC_DEFINE([HAVE_C99_VLAS], [1], [C99-style VLA support])
fi

AC_MSG_CHECKING([for C99 flexible array member support])
AC_COMPILE_IFELSE([AC_LANG_SOURCE([[struct flex { int a; int b[]; }; ]])],
	[have_c99_fams=yes],
	[have_c99_fams=no])
AC_MSG_RESULT($have_c99_fams)
if test "x$have_c99_fams" = "xyes"; then
	AC_DEFINE([HAVE_C99_FAMS], [1], [C99-style flexible array member support])
fi

dnl --------------------------------------------------------------------------
dnl check whether fseek allows to seek past EOF or not

if test "x$posix_fseek" = "xunknown"; then
	AC_MSG_CHECKING([if fseek allows to go past EOF])
	AC_RUN_IFELSE([AC_LANG_PROGRAM([[
		#include <stdio.h>
		#include <string.h>
	]], [[
		unsigned char expected[] = {0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF};
		unsigned char buf[sizeof(expected)];

		{
			FILE *fp = fopen("conftest.bin", "wb");
			if (!fp)
				return 1;

			if (fputc('\x80', fp) == EOF) {
				fclose(fp);
				return 2;
			}
			if (fseek(fp, 5, SEEK_CUR) < 0) {
				fclose(fp);
				return 3;
			}
			if (fputc('\xFF', fp) == EOF) {
				fclose(fp);
				return 4;
			}
			if (fclose(fp) == EOF)
				return 5;
		}

		{
			FILE *fp = fopen("conftest.bin", "rb");
			if (!fp)
				return 6;

			if (fseek(fp, 0, SEEK_END) < 0) {
				fclose(fp);
				return 7;
			}

			long length = ftell(fp);
			if (length < 0 || length != sizeof(expected)) {
				fclose(fp);
				return 8;
			}

			// back to the beginning
			if (fseek(fp, 0, SEEK_SET) < 0) {
				fclose(fp);
				return 9;
			}

			if (fread(buf, 1, sizeof(buf), fp) != sizeof(buf)) {
				fclose(fp);
				return 10;
			}

			if (fclose(fp) == EOF)
				return 11;

			// eh
			remove("conftest.bin");
		}

		// compare what we got
		if (memcmp(buf, expected, sizeof(buf)))
			return 12;

		// yay!
		return 0;
	]])],
	[posix_fseek=yes],
	[posix_fseek=no],
	[] # err, the existing value above will suffice
	)

	AC_MSG_RESULT([$posix_fseek])
	if test "x$posix_fseek" != "xyes"; then
		AC_DEFINE([HAVE_NONPOSIX_FSEEK], [1], [fseek past EOF is broken])
	fi
fi

dnl --------------------------------------------------------------------------
dnl configure flags, optional dependencies

# SCHISM_PKGCONFIG_CHECK(USEVARAM, LINKVARAM, CHECKYESNO, LINKING, MODULE-NAMES,
#     PREFIX, USEDEFINE, DYNLOADDEFINE, USERFRIENDLYNAME)
# ------------------------------------------------------------------------------
AC_DEFUN([SCHISM_PKGCONFIG_CHECK], [
	AM_CONDITIONAL([$1], false)
	AM_CONDITIONAL([$2], false)

	if test "x$3" = "xcheck" || test "x$3" = "xyes"; then
		dnl use pkg-config, it'll deal with everything for us
		PKG_CHECK_MODULES([$6], [$5], [lib$6found=yes], [lib$6found=no])
		if test "x$lib$6found" = "xyes"; then
			AC_SUBST([$6_CFLAGS])
			AC_DEFINE([$7], [1], [$9 support])
			AM_CONDITIONAL([$1], true)
			if test "x$4" = "xyes" || (test "x$4" = "xcheck" && test "x$have_loadso" = "xno"); then
				AC_SUBST([$6_LIBS])
				AM_CONDITIONAL([$2], true)
			else
				if test "x$have_loadso" != "xyes"; then
					AC_MSG_ERROR([*** Failed to find a proper dynamic loading backend])
				fi
				AC_DEFINE([$8], [1], [Dynamically load $9 symbols])
			fi
		elif test "x$3" = "xyes"; then
			AC_MSG_ERROR([*** Failed to find $9])
		fi
	fi
])

SCHISM_PKGCONFIG_CHECK([USE_FLAC], [LINK_TO_FLAC], [$with_flac], [$FLAC_LINKING], [flac], [FLAC], [USE_FLAC], [FLAC_DYNAMIC_LOAD], [FLAC])
SCHISM_PKGCONFIG_CHECK([USE_JACK], [LINK_TO_JACK], [$with_jack], [$JACK_LINKING], [jack], [JACK], [USE_JACK], [JACK_DYNAMIC_LOAD], [JACK MIDI])
SCHISM_PKGCONFIG_CHECK([USE_GSTREAMER], [LINK_TO_GSTREAMER], [$with_gstreamer], [$GSTREAMER_LINKING], [gstreamer-1.0 gstreamer-pbutils-1.0 gstreamer-audio-1.0], [GSTREAMER], [USE_GSTREAMER], [GSTREAMER_DYNAMIC_LOAD], [GStreamer sample loading])
SCHISM_PKGCONFIG_CHECK([USE_AVFORMAT], [LINK_TO_AVFORMAT], [$with_avformat], [$AVFORMAT_LINKING], [libavformat libavcodec libavutil], [AVFORMAT], [USE_AVFORMAT], [AVFORMAT_DYNAMIC_LOAD], [FFmpeg sample loading])
SCHISM_PKGCONFIG_CHECK([USE_ZLIB], [LINK_TO_ZLIB], [$with_zlib], [$ZLIB_LINKING], [zlib], [ZLIB], [USE_ZLIB], [ZLIB_DYNAMIC_LOAD], [zlib])
SCHISM_PKGCONFIG_CHECK([USE_BZIP2], [LINK_TO_BZIP2], [$with_bzip2], [$BZIP2_LINKING], [bzip2], [BZIP2], [USE_BZIP2], [BZIP2_DYNAMIC_LOAD], [bzip2])
SCHISM_PKGCONFIG_CHECK([USE_LZMA], [LINK_TO_LZMA], [$with_lzma], [$LZMA_LINKING], [liblzma], [LZMA], [USE_LZMA], [LZMA_DYNAMIC_LOAD], [liblzma])
SCHISM_PKGCONFIG_CHECK([USE_ZSTD], [LINK_TO_ZSTD], [$with_zstd], [$ZSTD_LINKING], [libzstd], [ZSTD], [USE_ZSTD], [ZSTD_DYNAMIC_LOAD], [zstd])
SCHISM_PKGCONFIG_CHECK([USE_SDL3], [LINK_TO_SDL3], [$with_sdl3], [$SDL3_LINKING], [sdl3], [SDL3], [SCHISM_SDL3], [SDL3_DYNAMIC_LOAD], [SDL 3])
SCHISM_PKGCONFIG_CHECK([USE_SDL2], [LINK_TO_SDL2], [$with_sdl2], [$SDL2_LINKING], [sdl2], [SDL2], [SCHISM_SDL2], [SDL2_DYNAMIC_LOAD], [SDL 2])

dnl -- need to define this globally for wii hax
libSDL12found=no
SCHISM_PKGCONFIG_CHECK([USE_SDL12], [LINK_TO_SDL12], [$with_sdl12], [$SDL12_LINKING], [sdl], [SDL12], [SCHISM_SDL12], [SDL12_DYNAMIC_LOAD], [SDL 1.2])

if test "x$use_wii" = "xyes" && test "x$libSDL12found" = "xyes"; then
	dnl -- we don't want SDLmain, but pkgconfig gives it anyway.
	dnl -- so we just remove it here. hacky yes i know
	SDL12_LIBS="-lopengx $(printf "%s" "$SDL12_LIBS" | "$SED" 's/-lSDLmain//g')"
	AC_SUBST([SDL12_LIBS])
fi

dnl -- this one is special
AM_CONDITIONAL([USE_ALSA], false)
AM_CONDITIONAL([LINK_TO_ALSA], false)
if test "x$with_alsa" = "xcheck" || test "x$with_alsa" = "xyes"; then
	saved_LIBS="$LIBS"
	AC_CHECK_LIB([asound], [snd_seq_open], [alsa_found=yes], [alsa_found=no])
	if test "x$alsa_found" = "xyes"; then
		AM_CONDITIONAL([USE_ALSA], true)
		AC_DEFINE([USE_ALSA], [1], [ALSA MIDI support])
		if test "x$ALSA_LINKING" = "xyes"; then
			AM_CONDITIONAL([LINK_TO_ALSA], true)
		else
			LIBS="$saved_LIBS"
			if test "x$have_loadso" != "xyes"; then
				AC_MSG_ERROR([*** Failed to find a proper dynamic loading backend])
			fi
			AC_DEFINE([ALSA_DYNAMIC_LOAD], [1], [Dynamically load ALSA symbols])
		fi
	elif test "x$with_alsa" = "xyes"; then
		AC_MSG_ERROR([*** Failed to find ALSA])
	fi
fi

dnl -- this one too
AM_CONDITIONAL([USE_MEDIAFOUNDATION], false)
if test "x$with_mediafoundation" = "xcheck" || test "x$with_mediafoundation" = "xyes"; then
	dnl requires Windows 7 or newer, but doesn't link to the libraries to keep
	dnl XP/Vista also working
	dnl XXX this ought to be more specific
	if test "x$use_win32" = "xyes"; then
		AM_CONDITIONAL([USE_MEDIAFOUNDATION], true)
		AC_DEFINE([USE_MEDIAFOUNDATION], [1], [Use Media Foundation sample loading])
	elif test "x$with_mediafoundation" = "xyes"; then
		AC_MSG_ERROR([*** Failed to find Media Foundation])
	fi
fi

dnl Function to find a library in the compiler search path, lifted from SDL
find_lib()
{
	gcc_bin_path=[`$CC -print-search-dirs 2>/dev/null | $FGREP programs: | sed 's/[^=]*=\(.*\)/\1/' | sed 's/:/ /g'`]
	gcc_lib_path=[`$CC -print-search-dirs 2>/dev/null | $FGREP libraries: | sed 's/[^=]*=\(.*\)/\1/' | sed 's/:/ /g'`]
	env_lib_path=[`echo $LIBS $LDFLAGS $* | sed 's/-L[ ]*//g'`]
	if test "$cross_compiling" = yes; then
		host_lib_path=""
	else
		host_lib_path="/usr/$base_libdir /usr/local/$base_libdir"
	fi
	for path in $env_lib_path $gcc_bin_path $gcc_lib_path $host_lib_path; do
		lib=[`ls -- $path/$1 2>/dev/null | sed 's,.*/,,' | "$SORT" -V -r | $AWK 'BEGIN{FS="."}{ print NF, $0 }' | "$SORT" -n -s | sed 's,[0-9]* ,,' | head -1`]
		if test x$lib != x; then
			echo $lib
			return
		fi
	done
}

AM_CONDITIONAL([USE_X11], [false])
AM_CONDITIONAL([LINK_TO_X11], [false])
AC_PATH_X
AC_PATH_XTRA
if test "x$have_x" = "xyes"; then
	case "$host" in
		*-*-darwin*)
			dnl Apple now puts this in /opt/X11 ?
			x11_lib='/opt/X11/lib/libX11.6.dylib'
			;;
		*-*-openbsd*)
			x11_lib='libX11.so'
			;;
		*)
			x11_lib=[`find_lib "libX11.so.*" "$X_LIBS -L/usr/X11/$base_libdir -L/usr/X11R6/$base_libdir" | sed 's/.*\/\(.*\)/\1/; q'`]
			;;
	esac

	if test "x$have_loadso" != "xyes" && test "x$X11_LINKING" = "xno"; then
		AC_MSG_ERROR([*** Failed to find a proper dynamic loading backend])
	fi

	AC_DEFINE([SCHISM_USE_X11], [1], [ ])

	AM_CONDITIONAL([USE_X11], [true])

	if test "x$have_loadso" = "xyes" && test "x$X11_LINKING" = "xno" && test "x$x11_lib" != "x"; then
		echo "-- dynamic libX11 -> $x11_lib"
		AC_DEFINE_UNQUOTED(X11_LIBRARY_LIBX11_PATH, "$x11_lib", [ ])
		AC_DEFINE([X11_DYNAMIC_LOAD], [1], [ ])
	else
		X11_LINKING=yes
		EXTRA_LDFLAGS="$EXTRA_LDFLAGS $X_LIBS -lX11"
		AM_CONDITIONAL([LINK_TO_X11], [true])
	fi

	AC_SUBST([X_CFLAGS])
	AC_SUBST([X_LIBS])
fi

dnl --------------------------------------------------------------------------

if test "x$USE_OPL2" = "xyes"; then
	AC_DEFINE([OPLSOURCE], [2], [Which OPL chip to emulate])
	AM_CONDITIONAL([USE_OPL2], [true])
else
	AC_DEFINE([OPLSOURCE], [3], [Which OPL chip to emulate])
	AM_CONDITIONAL([USE_OPL2], [false])
fi

dnl --------------------------------------------------------------------------

dnl fortify needs -O; do this early so ADD_OPT can override with higher -O level
project_CFLAGS=""
if test x$ADD_FORTIFY \!= xno; then
	project_CFLAGS="$project_CFLAGS -O -D_FORTIFY_SOURCE=2"
fi

dnl place extra optimizations after existing cflags so that they can override
dnl override whatever flags might exist by default (-g -O2 usually)
if test x$ADD_OPT \!= xno; then
	if test x$ADD_DEBUG \!= xno || test x$ADD_PROFILING \!= xno; then
		AC_MSG_NOTICE([You aren't supposed to use --enable-debug or --enable-profiling together with --enable-extra-opt!!])
	fi
	ADD_OPT="-Ofast -g0 -s -fno-exceptions -march=native"
	project_CFLAGS="$project_CFLAGS $ADD_OPT"
fi

if test x$ADD_LUDICROUS \!= xno; then
	ADD_WARN=yes
	project_CFLAGS="$project_CFLAGS -Werror"
fi

dnl ... but put the warnings first, to make it possible to quiet certain
dnl warnings if necessary, while still providing most of the benefit
if test x$ADD_WARN \!= xno; then
	ADD_WARN="-Wall -Wextra -Winline -Wshadow -Wwrite-strings -Waggregate-return -Wpacked"
	ADD_WARN="$ADD_WARN -Wstrict-prototypes -Wmissing-prototypes -Wmissing-declarations -Wnested-externs"
	project_CFLAGS="$ADD_WARN $project_CFLAGS"
fi

if test x$ADD_PROFILING \!= xno || test x$ADD_DEBUG \!= xno; then
	project_CFLAGS="$project_CFLAGS -g -O0"
	project_OBJCFLAGS="$project_OBJCFLAGS -g -O0"
	SDL_LIBS="$SDL_LIBS -g -O0"
	AC_SUBST(SDL_LIBS)
fi
if test x$ADD_PROFILING \!= xno; then
	project_CFLAGS="$project_CFLAGS -pg"
	project_OBJCFLAGS="$project_OBJCFLAGS -pg"
	SDL_LIBS="$SDL_LIBS -pg"
	AC_SUBST(SDL_LIBS)
fi

AC_SUBST([project_CFLAGS])
AC_SUBST([project_OBJCFLAGS])

dnl --------------------------------------------------------------------------
dnl We error on these things everywhere, simply because they make sense for
dnl Schism's case.

# SCHISM_CHECK_COMPILE_FLAG(FLAG)
# -------------------------------
AC_DEFUN([SCHISM_CHECK_COMPILE_FLAG], [
	AC_MSG_CHECKING([for $1 support])
	old_CFLAGS="$CFLAGS"
	CFLAGS="$CFLAGS $1"
	AC_COMPILE_IFELSE(
		[AC_LANG_PROGRAM([[]], [[return 0;]])],
		[have_compile_flag=yes],
		[have_compile_flag=no])
	AC_MSG_RESULT([$have_compile_flag])
	if test "x$have_compile_flag" = "xno"; then
		CFLAGS="$old_CFLAGS"
	fi
])

# SCHISM_CHECK_LINKER_FLAG(FLAG)
# ------------------------------
AC_DEFUN([SCHISM_CHECK_LINKER_FLAG], [
	AC_MSG_CHECKING([for $1 support])
	old_LDFLAGS="$LDFLAGS"
	LDFLAGS="$LDFLAGS $1"
	AC_LINK_IFELSE(
		[AC_LANG_PROGRAM([[]], [[return 0;]])],
		[have_linker_flag=yes],
		[have_linker_flag=no])
	AC_MSG_RESULT([$have_linker_flag])
	if test "x$have_linker_flag" = "xno"; then
		LDFLAGS="$old_LDFLAGS"
	fi
])

dnl Make clang actually error on unknown flags, so we don't spam with
dnl stupid errors that drown out real problems.
SCHISM_CHECK_COMPILE_FLAG([-Werror=unknown-warning-option])

dnl Unlike a grand -Werror, this one could be rather important:
dnl functions returning random values are no good under any circumstances.
SCHISM_CHECK_COMPILE_FLAG([-Werror=return-type])

dnl GCC by default does not error for mesopotamian pre-ANSI C constructs
dnl before GCC 14. Enforce C99 function and variable declarations.
SCHISM_CHECK_COMPILE_FLAG([-Werror=implicit-int])
SCHISM_CHECK_COMPILE_FLAG([-Werror=implicit-function-declaration])
SCHISM_CHECK_COMPILE_FLAG([-Werror=old-style-declaration])
SCHISM_CHECK_COMPILE_FLAG([-Werror=old-style-definition])

dnl Error for misc. undefined behavior.
SCHISM_CHECK_COMPILE_FLAG([-Werror=write-strings])
SCHISM_CHECK_COMPILE_FLAG([-Werror=restrict])
SCHISM_CHECK_COMPILE_FLAG([-Werror=overlength-strings])

dnl disable this for now; clang is very strict about this.
dnl on windows in particular, functions return FARPROC, which
dnl is a function pointer type; it is *intended* for these to
dnl be converted to the type they actually are, but clang is none
dnl the wiser, and throws an error for it anyway.
dnl a workaround might be to cast to (void *) beforehand, but that
dnl feels even more jank than just casting the pointer type in the
dnl first place.
dnl
dnl SCHISM_CHECK_COMPILE_FLAG([-Werror=cast-function-type])

dnl Do not link libatomic by default when using atomic routines.
dnl This allows us to check for linking errors below, so we can
dnl use our own atomic implementation around mutexes.
SCHISM_CHECK_LINKER_FLAG([-fno-link-libatomic])

# SCHISM_CHECK_ATOMIC(NAME, PROGRAM, DEFINE, DEFINEDESC, USERFRIENDLYNAME)
# ------------------------------------------------------------------------
AC_DEFUN([SCHISM_CHECK_ATOMIC], [
	AC_MSG_CHECKING([for $5 atomics])

	AC_LINK_IFELSE([AC_LANG_SOURCE([[
		#ifdef HAVE_STDINT_H
		#include <stdint.h>
		#endif

		$2
	]])], [
		haveit=yes

		# mingw-lite embeds -latomic into the default linker options
		# because... reasons. SO we have to check after the fact whether
		# it linked to libatomic or not, and punt if it is there. NASTY
		if test "x$use_win32" = "xyes" && ! test "x$OBJDUMP" = "x"; then
			if "$OBJDUMP" -p "conftest$EXEEXT" | grep 'DLL Name' | grep 'libatomic' >/dev/null 2>&1; then
				haveit=no
			fi
		fi
	], [haveit=no])
	AC_MSG_RESULT([$haveit])

	if test "x$haveit" = "xyes"; then
		AC_DEFINE($3, 1, $4)
	fi
])

# SCHISM_CHECK_C11_ATOMICS(SIZE)
# ------------------------------
AC_DEFUN([SCHISM_CHECK_C11_ATOMICS], [
	SCHISM_CHECK_ATOMIC([C11_$1], [
		#include <stdatomic.h>

		int main(int argc, char **argv)
		{
			_Atomic volatile int$1_t x;
			int$1_t argc_ = argc;
			int r;
			atomic_store(&x, 0);
			r |= atomic_fetch_add(&x, argc);
			r |= atomic_compare_exchange_strong(&x, &argc_, 2);
			return r;
		}
	], [HAVE_C11_$1_ATOMICS], [$1-bit C11 atomics support (atomic_fetch_add)], [C11 $1-bit])
])

SCHISM_CHECK_C11_ATOMICS([32])
SCHISM_CHECK_C11_ATOMICS([64])

# SCHISM_CHECK_GCC47_ATOMICS(SIZE)
# --------------------------------
AC_DEFUN([SCHISM_CHECK_GCC47_ATOMICS], [
	SCHISM_CHECK_ATOMIC([GCC47_$1], [
		int main(int argc, char **argv)
		{
			volatile int$1_t x = 0;
			int$1_t argc_ = argc;
			int$1_t r = 0;
			r |= __atomic_fetch_add(&x, argc, __ATOMIC_SEQ_CST);
			r |= __atomic_compare_exchange(&x, &argc_, &r, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
			return r;
		}
	], [HAVE_GCC47_$1_ATOMICS], [$1-bit GCC 4.7 atomics support (__atomic_fetch_add)], [GCC 4.7 $1-bit])
])

SCHISM_CHECK_GCC47_ATOMICS([32])
SCHISM_CHECK_GCC47_ATOMICS([64])

# SCHISM_CHECK_GCC41_ATOMICS(SIZE)
# --------------------------------
AC_DEFUN([SCHISM_CHECK_GCC41_ATOMICS], [
	SCHISM_CHECK_ATOMIC([GCC41_$1], [
		int main(int argc, char **argv)
		{
			volatile int$1_t x = 0;
			int r = 0;
			r |= __sync_fetch_and_add(&x, argc);
			r |= __sync_bool_compare_and_swap(&x, argc, 2);
			return r;
		}
	], [HAVE_GCC41_$1_ATOMICS], [$1-bit GCC 4.1 atomics support (__sync_fetch_and_add)], [GCC 4.1 $1-bit])
])

SCHISM_CHECK_GCC41_ATOMICS([32])
SCHISM_CHECK_GCC41_ATOMICS([64])

# SCHISM_CHECK_WIN32_ATOMICS(SIZE)
# --------------------------------
AC_DEFUN([SCHISM_CHECK_WIN32_ATOMICS], [
	SCHISM_CHECK_ATOMIC([WIN32_$1], [
		#include <windows.h>

		int main(int argc, char **argv)
		{
			volatile LONG$2 x = 0;
			int r = 0;
			r |= InterlockedCompareExchange$2(&x, 123, argc);
			r |= InterlockedExchangeAdd$2(&x, 123);
			return r;
		}
	], [HAVE_WIN32_$1_ATOMICS], [$1-bit Win32 atomics support (InterlockedCompareExchange)], [Win32 $1-bit])
])

SCHISM_CHECK_WIN32_ATOMICS([32], [])
SCHISM_CHECK_WIN32_ATOMICS([64], [64])

dnl --------------------------------------------------------------------------
dnl check for a target. TARGET is what to pass to the compiler, DEFINE is what
dnl to #define as 1, and NAME is the user-visible name

# SCHISM_CHECK_TARGET(TARGET, DEFINE, ADDCFLAGS, PROGRAM, NAME)
# -------------------------------------------------------------
AC_DEFUN([SCHISM_CHECK_TARGET], [
	AC_MSG_CHECKING([for $5 support])
	old_CFLAGS="$CFLAGS"
	CFLAGS="$CFLAGS $1 $3"
	AC_COMPILE_IFELSE(
		[AC_LANG_SOURCE($4)],
		[have_compile_flag=yes],
		[have_compile_flag=no])
	AC_MSG_RESULT([$have_compile_flag])
	CFLAGS="$old_CFLAGS"
	if test "x$have_compile_flag" = "xyes"; then
		AC_DEFINE([$2], [1], [$5 support])
		CFLAGS="$CFLAGS $3"
	fi
])

SCHISM_CHECK_TARGET([-msse2],     [SCHISM_SSE2],     [],
[[
#include <immintrin.h>
extern __m128i test(__m128i a, __m128i b)
{
	return _mm_min_epu8(a, b);
}
]], [SSE2])
SCHISM_CHECK_TARGET([-msse4.1],   [SCHISM_SSE41],    [],
[[
#include <immintrin.h>
extern __m128i test(__m128i a, __m128i b)
{
	return _mm_min_epi8(a, b);
}
]], [SSE4.1])
SCHISM_CHECK_TARGET([-mavx2],     [SCHISM_AVX2],     [],
[[
#include <immintrin.h>
extern __m256i test(__m256i a, __m256i b)
{
	return _mm256_min_epi8(a, b);
}
]], [AVX2])
SCHISM_CHECK_TARGET([-mavx512bw], [SCHISM_AVX512BW], [],
[[
#include <immintrin.h>
extern __m512i test(__m512i a, __m512i b)
{
	return _mm512_min_epi8(a, b);
}
]], [AVX512BW])
SCHISM_CHECK_TARGET([-maltivec],  [SCHISM_ALTIVEC],  [-mabi=altivec],
[[
#include <altivec.h>
extern vector signed char test(vector signed char a, vector signed char b)
{
	return vec_min(a, b);
}
]], [AltiVec])
AM_CONDITIONAL([SCHISM_ALTIVEC], [test "x$have_compile_flag" = "xyes"])
SCHISM_CHECK_TARGET([], [SCHISM_NEON], [],
[[
#include <arm_neon.h>
extern int8x16_t test(int8x16_t a, int8x16_t b)
{
	return vminq_s8(a, b);
}
]], [ARM NEON])

dnl --------------------------------------------------------------------------
dnl check for #pragma pack(push, 1) support
dnl XXX we can also check for __attribute__((__packed__)) as well
dnl and the old #pragma pack(1) syntax

AC_MSG_CHECKING([for packed structure support])
AC_COMPILE_IFELSE(
	[AC_LANG_SOURCE([[
		#include <stdint.h>
		#include <stddef.h>

		#pragma pack(push, 1)

		struct nice {
			uint64_t a;
			uint8_t b[2];
			uint32_t c;
			uint16_t d[2];
		};

		#pragma pack(pop)

		#define STATICASSERTYES(cond) \
			typedef int PRIV_STATIC_ASSERT_##__COUNTER__[(cond) ? 1 : -1]

		/* first, verify size */
		STATICASSERTYES(sizeof(struct nice) == 18);

		/* then, verify the offsets. */
		STATICASSERTYES(offsetof(struct nice, b) == 8);
		STATICASSERTYES(offsetof(struct nice, c) == 10);
		STATICASSERTYES(offsetof(struct nice, d) == 14);
	]])],
	[have_pragma_pack=yes],
	[have_pragma_pack=no])
AC_MSG_RESULT([$have_pragma_pack])
if test "x$have_pragma_pack" = "xyes"; then
	AC_DEFINE([SCHISM_PRAGMA_PACK], [1], [#pragma pack support])
fi

dnl --------------------------------------------------------------------------

AM_CONDITIONAL([BUILD_TESTS], [test "x$BUILD_TESTS" = "xyes"])

dnl --------------------------------------------------------------------------

AC_CONFIG_FILES([Makefile])
AC_OUTPUT

dnl --------------------------------------------------------------------------
dnl These are shipped in the release tarball, so we don't want to regenerate
dnl them after configure is run.

if test -e "auto/default-font.c"; then
	touch "auto/default-font.c"
fi

if test "x$PERL" = "x"; then
	if test -e "auto/helptext.c"; then
		touch "auto/helptext.c"
	fi
fi

dnl --------------------------------------------------------------------------
dnl old build config filename; it overrides the regular include paths, so it
dnl has to be removed before we can start building

if test -e "config.h"; then
	rm "config.h"
fi
