
# -I$(top_srcdir) finds <glib/gprintf.h> as an installed tree does.
AM_CPPFLAGS = -I$(top_srcdir) -I$(top_srcdir)/glib -I$(top_builddir)/glib

TESTS = \
        array-test      \
        dirname-test    \
        fileutils-test  \
        hash-test       \
        keyfile-test    \
        list-test       \
        node-test       \
        printf-test     \
        relation-test   \
        slist-test      \
        spawn-test      \
        string-test     \
        strfunc-test    \
        tree-test       \
        type-test       \
        utf8-test

noinst_PROGRAMS = $(TESTS)

array_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
dirname_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
fileutils_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
hash_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
keyfile_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
list_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
node_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
printf_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
relation_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
slist_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
spawn_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
string_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
strfunc_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
tree_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
type_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
utf8_test_LDADD = $(top_builddir)/glib/libglib-1.4.la
