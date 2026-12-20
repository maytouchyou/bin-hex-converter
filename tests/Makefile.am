TESTS_ENVIRONMENT = CK_VERBOSITY=$(CK_VERBOSITY)
TESTS = upstream
check_PROGRAMS = upstream

upstream_SOURCES = upstream.cpp
upstream_CXXFLAGS = -I$(top_builddir)/src $(CHECK_CFLAGS)
upstream_LDADD = $(top_builddir)/src/libbin-hex-converter.la $(CHECK_LIBS)

.ts.cpp:
	checkmk $< > $@
