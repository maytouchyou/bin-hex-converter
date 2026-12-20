bin_PROGRAMS=bin-hex-converter
bin_hex_converter_SOURCES=main.cpp
bin_hex_converter_LDADD=libbin-hex-converter.la
bin_hex_converter_CPPFLAGS = -DLOCALE_PATH=\"$(localedir)\"

lib_LTLIBRARIES = libbin-hex-converter.la
libbin_hex_converter_la_SOURCES = converter.cpp
libbin_hex_converter_la_LDFLAGS = -version-info 1:0:0
include_HEADERS = converter.h

dist_man1_MANS = bin-hex-converter.1
noinst_DATA = README.md

bin-hex-converter.1: bin-hex-converter
	$(HELP2MAN) --no-info -o $@ $(builddir)/bin-hex-converter

README.md: bin-hex-converter.1
	$(PANDOC) -f man -t gfm $< -o $@

CLEANFILES = bin-hex-converter.1 README.md
