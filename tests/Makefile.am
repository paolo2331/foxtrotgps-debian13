AM_CPPFLAGS = -I$(top_srcdir)/src $(GLIB_CFLAGS)

check_PROGRAMS = test-converter
TESTS = $(check_PROGRAMS)

test_converter_SOURCES = test-converter.c
test_converter_LDADD = $(GLIB_LIBS) -lm
