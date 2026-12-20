AC_PREREQ([2.71])
AC_INIT([bin-hex-converter], [0.0.1], [user@alt.ru], [bin-hex-converter])
AM_INIT_AUTOMAKE([foreign])

LT_INIT([disable-static])
DX_INIT_DOXYGEN([bin-hex-converter])

AM_GNU_GETTEXT([external])
AM_GNU_GETTEXT_REQUIRE_VERSION([0.21])
AC_CONFIG_SRCDIR([src/converter.cpp])
AC_CONFIG_HEADERS([config.h])

AC_PATH_PROG([HELP2MAN], [help2man])
AS_IF([test -z "$HELP2MAN"], [AC_MSG_ERROR([help2man not found])])

AC_PATH_PROG([PANDOC], [pandoc])
AS_IF([test -z "$PANDOC"], [AC_MSG_ERROR([pandoc not found])])

# Joint pkgconfig library/include tests
PKG_CHECK_MODULES([CHECK],[check])

# Checks for programs.
AC_PROG_CXX

# Checks for libraries.
AC_CHECK_FUNCS([realpath setlocale])

# Checks for header files.
AC_CHECK_HEADERS([libintl.h locale.h stdlib.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_CHECK_HEADER_STDBOOL
AC_TYPE_SIZE_T

# Checks for library functions.

AC_CONFIG_FILES([Makefile po/Makefile.in src/Makefile tests/Makefile Doxyfile])
AC_OUTPUT
