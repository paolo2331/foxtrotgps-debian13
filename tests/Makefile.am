AM_CPPFLAGS = -I$(top_srcdir)/src $(GLIB_CFLAGS) $(GTK_CFLAGS)

check_PROGRAMS = test-converter test-ui-resources
TESTS = test-converter ui-resource-smoke.sh visual-regression.sh track-open-smoke.sh

test_converter_SOURCES = test-converter.c
test_converter_LDADD = $(GLIB_LIBS) -lm

test_ui_resources_SOURCES = test-ui-resources.c
test_ui_resources_LDADD = $(GTK_LIBS)

EXTRA_DIST = README.md visual-baseline/main-window.png \
	visual-baseline/poi-add.png visual-baseline/track-list.png track-open-smoke.sh
