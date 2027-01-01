AUTOMAKE_OPTIONS = subdir-objects

AM_CPPFLAGS = \
	-I../include -I$(top_srcdir)/include \
	-I../common -I$(top_srcdir)/common \
	@LIBCERROR_CPPFLAGS@ \
	@LIBCTHREADS_CPPFLAGS@ \
	@LIBCDATA_CPPFLAGS@ \
	@LIBCLOCALE_CPPFLAGS@ \
	@LIBCNOTIFY_CPPFLAGS@ \
	@LIBCSPLIT_CPPFLAGS@ \
	@LIBUNA_CPPFLAGS@ \
	@LIBCFILE_CPPFLAGS@ \
	@LIBCPATH_CPPFLAGS@ \
	@LIBBFIO_CPPFLAGS@ \
	@LIBFCACHE_CPPFLAGS@ \
	@LIBFDATA_CPPFLAGS@ \
	@LIBFDATETIME_CPPFLAGS@ \
	@LIBFWNT_CPPFLAGS@ \
	@PTHREAD_CPPFLAGS@ \
	@LIBHIBR_DLL_IMPORT@

BUILT_SOURCES = package.m4

check_AUTOTESTS = \
	test_library \
	test_manpages \
	test_tools

check_PROGRAMS = \
	hibr_test_compressed_page_data \
	hibr_test_compressed_page_map \
	hibr_test_debug \
	hibr_test_error \
	hibr_test_file \
	hibr_test_io_handle \
	hibr_test_notify \
	hibr_test_support \
	hibr_test_tools_getopt \
	hibr_test_tools_info_handle \
	hibr_test_tools_mount_file_entry \
	hibr_test_tools_mount_file_system \
	hibr_test_tools_mount_handle \
	hibr_test_tools_output \
	hibr_test_tools_signal

hibr_test_compressed_page_data_SOURCES = \
	hibr_test_compressed_page_data.c \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_unused.h

hibr_test_compressed_page_data_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_compressed_page_map_SOURCES = \
	hibr_test_compressed_page_map.c \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_unused.h

hibr_test_compressed_page_map_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_debug_SOURCES = \
	hibr_test_debug.c \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_unused.h

hibr_test_debug_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_error_SOURCES = \
	hibr_test_error.c \
	hibr_test_libhibr.h \
	hibr_test_macros.h \
	hibr_test_unused.h

hibr_test_error_LDADD = \
	../libhibr/libhibr.la

hibr_test_file_SOURCES = \
	hibr_test_file.c \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_getopt.c hibr_test_getopt.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libcnotify.h \
	hibr_test_libfcache.h \
	hibr_test_libfdata.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h

hibr_test_file_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCTHREADS_LIBADD@ \
	@LIBCERROR_LIBADD@ \
	@PTHREAD_LIBADD@

hibr_test_io_handle_SOURCES = \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_io_handle.c \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libfcache.h \
	hibr_test_libfdata.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_unused.h

hibr_test_io_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBFDATA_LIBADD@ \
	@LIBFCACHE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_notify_SOURCES = \
	hibr_test_function_hooks.c hibr_test_function_hooks.h \
	hibr_test_libcerror.h \
	hibr_test_libhibr.h \
	hibr_test_macros.h \
	hibr_test_notify.c \
	hibr_test_unused.h

hibr_test_notify_LDADD = \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_support_SOURCES = \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_getopt.c hibr_test_getopt.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libcnotify.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_support.c

hibr_test_support_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBCPATH_LIBADD@ \
	@LIBCFILE_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCSPLIT_LIBADD@ \
	@LIBCNOTIFY_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_getopt_SOURCES = \
	../hibrtools/hibrtools_getopt.c ../hibrtools/hibrtools_getopt.h \
	hibr_test_macros.h \
	hibr_test_tools_getopt.c \
	hibr_test_unused.h

hibr_test_tools_getopt_LDADD = \
	@LIBCNOTIFY_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_info_handle_SOURCES = \
	../hibrtools/info_handle.c ../hibrtools/info_handle.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_info_handle.c \
	hibr_test_unused.h

hibr_test_tools_info_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_mount_file_entry_SOURCES = \
	../hibrtools/mount_file_entry.c ../hibrtools/mount_file_entry.h \
	../hibrtools/mount_file_system.c ../hibrtools/mount_file_system.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_mount_file_entry.c \
	hibr_test_unused.h

hibr_test_tools_mount_file_entry_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_mount_file_system_SOURCES = \
	../hibrtools/mount_file_system.c ../hibrtools/mount_file_system.h \
	hibr_test_libcerror.h \
	hibr_test_libhibr.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_mount_file_system.c \
	hibr_test_unused.h

hibr_test_tools_mount_file_system_LDADD = \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_mount_handle_SOURCES = \
	../hibrtools/mount_file_entry.c ../hibrtools/mount_file_entry.h \
	../hibrtools/mount_file_system.c ../hibrtools/mount_file_system.h \
	../hibrtools/mount_handle.c ../hibrtools/mount_handle.h \
	hibr_test_functions.c hibr_test_functions.h \
	hibr_test_libbfio.h \
	hibr_test_libcerror.h \
	hibr_test_libclocale.h \
	hibr_test_libcpath.h \
	hibr_test_libhibr.h \
	hibr_test_libuna.h \
	hibr_test_macros.h \
	hibr_test_memory.c hibr_test_memory.h \
	hibr_test_tools_mount_handle.c \
	hibr_test_unused.h

hibr_test_tools_mount_handle_LDADD = \
	@LIBBFIO_LIBADD@ \
	@LIBUNA_LIBADD@ \
	@LIBCLOCALE_LIBADD@ \
	@LIBCDATA_LIBADD@ \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

hibr_test_tools_output_SOURCES = \
	../hibrtools/hibrtools_output.c ../hibrtools/hibrtools_output.h \
	hibr_test_function_hooks.c hibr_test_function_hooks.h \
	hibr_test_libcerror.h \
	hibr_test_macros.h \
	hibr_test_tools_output.c \
	hibr_test_unused.h

hibr_test_tools_output_LDADD = \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@ \
	@LIBINTL@

hibr_test_tools_signal_SOURCES = \
	../hibrtools/hibrtools_signal.c ../hibrtools/hibrtools_signal.h \
	hibr_test_function_hooks.c hibr_test_function_hooks.h \
	hibr_test_libcerror.h \
	hibr_test_macros.h \
	hibr_test_tools_signal.c \
	hibr_test_unused.h

hibr_test_tools_signal_LDADD = \
	../libhibr/libhibr.la \
	@LIBCERROR_LIBADD@

AUTOM4TE = autom4te
AUTOTEST = $(AUTOM4TE) --language=autotest

SUFFIXES = .at

.at:
	$(AM_V_GEN)rm -f $@ $@.tmp; \
	$(AUTOTEST) -I '$(srcdir)' -o $@.tmp $< && \
	mv $@.tmp $@

atconfig: $(top_builddir)/config.status
	cd $(top_builddir) && $(SHELL) ./config.status tests/$@

check-build: $(check_PROGRAMS)

check-local: $(check_AUTOTESTS)
	@fail=0; \
	for test_suite in $(check_AUTOTESTS); do \
		$(AM_TESTS_ENVIRONMENT) $(SHELL) "./$$test_suite" $(TESTSUITEFLAGS) || fail=1; \
		echo ""; \
	done; \
	exit $$fail

clean-local:
	for test_suite in $(check_AUTOTESTS); do \
		test ! -f "$$test_suite" || $(SHELL) "./$$test_suite" --clean; \
	done

package.m4: $(top_srcdir)/configure.ac
	$(AM_V_GEN):; \
	{ \
	  echo 'm4_define([AT_PACKAGE_NAME], [$(PACKAGE_NAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_TARNAME], [$(PACKAGE_TARNAME)])' ; \
	  echo 'm4_define([AT_PACKAGE_VERSION], [$(PACKAGE_VERSION)])' ; \
	  echo 'm4_define([AT_PACKAGE_STRING], [$(PACKAGE_STRING)])' ; \
	  echo 'm4_define([AT_PACKAGE_BUGREPORT], [$(PACKAGE_BUGREPORT)])' ; \
	} > $@

test_inputs_libhibr.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) libhibr

test_inputs_hibrinfo.at: generate_test_inputs.sh
	$(SHELL) $(srcdir)/generate_test_inputs.sh $(PACKAGE_NAME) hibrinfo

test_library: \
	package.m4 \
	test_inputs_libhibr.at \
	test_library.at \
	test_macros.at

test_manpages: \
	package.m4 \
	test_manpages.at

test_tools: \
	package.m4 \
	test_inputs_hibrinfo.at \
	test_macros.at \
	test_tools.at

EXTRA_DIST = \
	data/file.1 \
	generate_test_inputs.sh \
	package.m4 \
	test_library.at \
	test_macros.at \
	test_manpages.at \
	test_tools.at

CLEANFILES = \
	$(check_AUTOTESTS) \
	*.exe \
	*.tmp \
	hibr_test_*.log \
	hibr_test_*.tmp \
	notify_stream.log \
	test_inputs_*.at

DISTCLEANFILES = \
	*.log \
	atconfig \
	Makefile \
	Makefile.in

