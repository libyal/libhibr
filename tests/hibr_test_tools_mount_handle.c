/*
 * Tools mount handle test program
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "hibr_test_functions.h"
#include "hibr_test_libcerror.h"
#include "hibr_test_libcpath.h"
#include "hibr_test_macros.h"
#include "hibr_test_memory.h"
#include "hibr_test_unused.h"

#include "../hibrtools/mount_handle.h"

/* Writes a hibernation file fixture to disk
 * Returns 1 if successful or 0 if not
 */
static int hibr_test_tools_mount_handle_write_fixture(
            const system_character_t *filename )
{
	FILE *file_stream        = NULL;
	libcerror_error_t *error = NULL;
	uint8_t *fixture_data    = NULL;
	size_t write_count       = 0;
	int result               = 0;

	fixture_data = (uint8_t *) memory_allocate(
	                            HIBR_TEST_FILE_FIXTURE_SIZE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "fixture_data",
	 fixture_data );

	result = hibr_test_create_file_fixture(
	          fixture_data,
	          HIBR_TEST_FILE_FIXTURE_SIZE,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_WRITE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               fixture_data,
	               HIBR_TEST_FILE_FIXTURE_SIZE );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) HIBR_TEST_FILE_FIXTURE_SIZE );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 fixture_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( fixture_data != NULL )
	{
		memory_free(
		 fixture_data );
	}
	return( 0 );
}

/* Tests the mount_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_HIBR_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test mount_handle_initialize with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( hibr_test_malloc_attempts_before_fail != -1 )
		{
			hibr_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
		}
		else
		{
			HIBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			HIBR_TEST_ASSERT_IS_NULL(
			 "mount_handle",
			 mount_handle );

			HIBR_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test mount_handle_initialize with memset failing
		 */
		hibr_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( hibr_test_memset_attempts_before_fail != -1 )
		{
			hibr_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
		}
		else
		{
			HIBR_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			HIBR_TEST_ASSERT_IS_NULL(
			 "mount_handle",
			 mount_handle );

			HIBR_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_HIBR_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_free function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_handle_free(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Test error cases
	 */
	result = mount_handle_free(
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_handle_signal_abort and mount_handle_set_path_prefix functions
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_handle_signal_abort_and_prefix(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	/* Test error cases with NULL handle
	 */
	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "/hibr" ),
	          6,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize handle and test regular & error cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          NULL,
	          6,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/hibr" ),
	          6,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = mount_handle_free(
	          &mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the mount_handle_open, mount_handle_get_file_entry_by_path and mount_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_mount_handle_open_close_and_lookup(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	mount_handle_t *error_handle     = NULL;
	mount_handle_t *mount_handle     = NULL;
	int result                       = 0;

	/* Test error cases with NULL handle
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "hibr_test_tools_mount_handle.tmp" ),
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize handle and write fixture
	 */
	result = hibr_test_tools_mount_handle_write_fixture(
	          _SYSTEM_STRING( "hibr_test_tools_mount_handle.tmp" ) );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open error cases
	 */
	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "hibr_test_tools_mount_handle_nonexistent.tmp" ),
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_HIBR_TEST_MEMORY )
	/* Test mount_handle_open with malloc failing
	 */
	hibr_test_malloc_attempts_before_fail = 0;

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "hibr_test_tools_mount_handle.tmp" ),
	          &error );

	if( hibr_test_malloc_attempts_before_fail != -1 )
	{
		hibr_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		HIBR_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_HIBR_TEST_MEMORY ) */

	/* Test mount_handle_open with missing file system (append fails)
	 */
	file_system               = mount_handle->file_system;
	mount_handle->file_system = NULL;

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "hibr_test_tools_mount_handle.tmp" ),
	          &error );

	mount_handle->file_system = file_system;
	file_system               = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test lookup before path prefix is set
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Set path prefix and open valid fixture
	 */
	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/hibr" ),
	          6,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "hibr_test_tools_mount_handle.tmp" ),
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_handle_get_file_entry_by_path error cases
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test mount_handle_get_file_entry_by_path regular cases
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/hibr1" ),
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/hibr1/" ),
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/nonexistent" ),
	          &file_entry,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Signal abort and close
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test signal_abort and close error paths on a separate handle
	 */
	result = mount_handle_initialize(
	          &error_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_system               = error_handle->file_system;
	error_handle->file_system = NULL;

	result = mount_handle_signal_abort(
	          error_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          error_handle,
	          &error );

	error_handle->file_system = file_system;
	file_system               = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_system_append_file(
	          error_handle->file_system,
	          NULL,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          error_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &error_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( error_handle != NULL )
	{
		if( file_system != NULL )
		{
			error_handle->file_system = file_system;
			file_system               = NULL;
		}
		mount_handle_free(
		 &error_handle,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		if( file_system != NULL )
		{
			mount_handle->file_system = file_system;
		}
		mount_handle_close(
		 mount_handle,
		 NULL );
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc HIBR_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] HIBR_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc HIBR_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] HIBR_TEST_ATTRIBUTE_UNUSED )
#endif
{
	HIBR_TEST_UNREFERENCED_PARAMETER( argc )
	HIBR_TEST_UNREFERENCED_PARAMETER( argv )

	HIBR_TEST_RUN(
	 "mount_handle_initialize",
	 hibr_test_tools_mount_handle_initialize );

	HIBR_TEST_RUN(
	 "mount_handle_free",
	 hibr_test_tools_mount_handle_free );

	HIBR_TEST_RUN(
	 "mount_handle_signal_abort_and_prefix",
	 hibr_test_tools_mount_handle_signal_abort_and_prefix );

	HIBR_TEST_RUN(
	 "mount_handle_open_close_and_lookup",
	 hibr_test_tools_mount_handle_open_close_and_lookup );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
