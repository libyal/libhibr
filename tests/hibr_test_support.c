/*
 * Library support functions test program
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
#include "hibr_test_getopt.h"
#include "hibr_test_libbfio.h"
#include "hibr_test_libcerror.h"
#include "hibr_test_libhibr.h"
#include "hibr_test_macros.h"
#include "hibr_test_memory.h"
#include "hibr_test_unused.h"

#if !defined( LIBHIBR_HAVE_BFIO )

LIBHIBR_EXTERN \
int libhibr_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

#endif /* !defined( LIBHIBR_HAVE_BFIO ) */

/* Tests the libhibr_get_version function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	version_string = libhibr_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBHIBR_VERSION_STRING,
	          9 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libhibr_get_access_flags_read function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_get_access_flags_read(
     void )
{
	int access_flags = 0;

	access_flags = libhibr_get_access_flags_read();

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBHIBR_ACCESS_FLAG_READ );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libhibr_get_access_flags_read_write function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_get_access_flags_read_write(
     void )
{
	int access_flags = 0;

	access_flags = libhibr_get_access_flags_read_write();

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 ( LIBHIBR_ACCESS_FLAG_READ | LIBHIBR_ACCESS_FLAG_WRITE ) );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libhibr_get_access_flags_write function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_get_access_flags_write(
     void )
{
	int access_flags = 0;

	access_flags = libhibr_get_access_flags_write();

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBHIBR_ACCESS_FLAG_WRITE );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libhibr_get_codepage function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_get_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int result               = 0;

	result = libhibr_get_codepage(
	          &codepage,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libhibr_get_codepage(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libhibr_set_codepage function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_set_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libhibr_set_codepage(
	          0,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libhibr_set_codepage(
	          -1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libhibr_check_file_signature function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_check_file_signature(
     const system_character_t *source )
{
	uint8_t buffer[ 512 ];
	char narrow_source[ 256 ];

	FILE *file_stream               = NULL;
	libcerror_error_t *error        = NULL;
	void *memset_result             = NULL;
	size_t write_count              = 0;
	int created_temp_file           = 0;
	int result                      = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 6;
	int test_number                 = 0;
#endif

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = hibr_test_get_narrow_source(
		          source,
		          narrow_source,
		          256,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check file signature
		 */
		result = libhibr_check_file_signature(
		          narrow_source,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		/* Create a temporary file with a valid signature
		 */
		memset_result = memory_set(
		                 buffer,
		                 0,
		                 sizeof( buffer ) );

		HIBR_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		buffer[ 0 ] = 'h';
		buffer[ 1 ] = 'i';
		buffer[ 2 ] = 'b';
		buffer[ 3 ] = 'r';

		file_stream = file_stream_open(
		               "hibr_test_support_signature.tmp",
		               FILE_STREAM_BINARY_OPEN_WRITE );

		HIBR_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		created_temp_file = 1;

		write_count = file_stream_write(
		               file_stream,
		               buffer,
		               sizeof( buffer ) );

		HIBR_TEST_ASSERT_EQUAL_SIZE(
		 "write_count",
		 write_count,
		 sizeof( buffer ) );

		result = file_stream_close(
		          file_stream );

		file_stream = NULL;

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libhibr_check_file_signature(
		          "hibr_test_support_signature.tmp",
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Rewrite temporary file without signature
		 */
		buffer[ 0 ] = 0;

		file_stream = file_stream_open(
		               "hibr_test_support_signature.tmp",
		               FILE_STREAM_BINARY_OPEN_WRITE );

		HIBR_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		write_count = file_stream_write(
		               file_stream,
		               buffer,
		               sizeof( buffer ) );

		HIBR_TEST_ASSERT_EQUAL_SIZE(
		 "write_count",
		 write_count,
		 sizeof( buffer ) );

		result = file_stream_close(
		          file_stream );

		file_stream = NULL;

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libhibr_check_file_signature(
		          "hibr_test_support_signature.tmp",
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( narrow_string_copy(
		     narrow_source,
		     "hibr_test_support_signature.tmp",
		     32 ) == NULL )
		{
			goto on_error;
		}
	}
	/* Test error cases
	 */
	result = libhibr_check_file_signature(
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

	result = libhibr_check_file_signature(
	          "",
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

	result = libhibr_check_file_signature(
	          "hibr_test_nonexistent_file.tmp",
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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libhibr_check_file_signature with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = libhibr_check_file_signature(
		          narrow_source,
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
	}
#endif /* defined( HAVE_HIBR_TEST_MEMORY ) */

	if( created_temp_file != 0 )
	{
		remove(
		 "hibr_test_support_signature.tmp" );
	}
	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( created_temp_file != 0 )
	{
		remove(
		 "hibr_test_support_signature.tmp" );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libhibr_check_file_signature_wide function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_check_file_signature_wide(
     const system_character_t *source )
{
	uint8_t buffer[ 512 ];
	wchar_t wide_source[ 256 ];

	FILE *file_stream               = NULL;
	libcerror_error_t *error        = NULL;
	void *memset_result             = NULL;
	size_t write_count              = 0;
	int created_temp_file           = 0;
	int result                      = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 6;
	int test_number                 = 0;
#endif

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = hibr_test_get_wide_source(
		          source,
		          wide_source,
		          256,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check file signature
		 */
		result = libhibr_check_file_signature_wide(
		          wide_source,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		/* Create a temporary file with a valid signature
		 */
		memset_result = memory_set(
		                 buffer,
		                 0,
		                 sizeof( buffer ) );

		HIBR_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		buffer[ 0 ] = 'h';
		buffer[ 1 ] = 'i';
		buffer[ 2 ] = 'b';
		buffer[ 3 ] = 'r';

		file_stream = file_stream_open(
		               "hibr_test_support_signature_wide.tmp",
		               FILE_STREAM_BINARY_OPEN_WRITE );

		HIBR_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		created_temp_file = 1;

		write_count = file_stream_write(
		               file_stream,
		               buffer,
		               sizeof( buffer ) );

		HIBR_TEST_ASSERT_EQUAL_SIZE(
		 "write_count",
		 write_count,
		 sizeof( buffer ) );

		result = file_stream_close(
		          file_stream );

		file_stream = NULL;

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libhibr_check_file_signature_wide(
		          L"hibr_test_support_signature_wide.tmp",
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Rewrite temporary file without signature
		 */
		buffer[ 0 ] = 0;

		file_stream = file_stream_open(
		               "hibr_test_support_signature_wide.tmp",
		               FILE_STREAM_BINARY_OPEN_WRITE );

		HIBR_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		write_count = file_stream_write(
		               file_stream,
		               buffer,
		               sizeof( buffer ) );

		HIBR_TEST_ASSERT_EQUAL_SIZE(
		 "write_count",
		 write_count,
		 sizeof( buffer ) );

		result = file_stream_close(
		          file_stream );

		file_stream = NULL;

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libhibr_check_file_signature_wide(
		          L"hibr_test_support_signature_wide.tmp",
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( wide_string_copy(
		     wide_source,
		     L"hibr_test_support_signature_wide.tmp",
		     37 ) == NULL )
		{
			goto on_error;
		}
	}
	/* Test error cases
	 */
	result = libhibr_check_file_signature_wide(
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

	result = libhibr_check_file_signature_wide(
	          L"",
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

	result = libhibr_check_file_signature_wide(
	          L"hibr_test_nonexistent_file.tmp",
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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libhibr_check_file_signature_wide with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = libhibr_check_file_signature_wide(
		          wide_source,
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
	}
#endif /* defined( HAVE_HIBR_TEST_MEMORY ) */

	if( created_temp_file != 0 )
	{
		remove(
		 "hibr_test_support_signature_wide.tmp" );
	}
	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( created_temp_file != 0 )
	{
		remove(
		 "hibr_test_support_signature_wide.tmp" );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libhibr_check_file_signature_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_check_file_signature_file_io_handle(
     const system_character_t *source )
{
	uint8_t empty_block[ 8192 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 sizeof( uint8_t ) * 8192 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	if( source != NULL )
	{
		/* Initialize test
		 */
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		source_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#endif
		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check file signature
		 */
		result = libhibr_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libhibr_check_file_signature_file_io_handle(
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

	/* Clean up
	 */
	if( source != NULL )
	{
		result = libbfio_handle_close(
		          file_io_handle,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		HIBR_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		HIBR_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		HIBR_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test check file signature with data too small
	 */
	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 1,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_check_file_signature_file_io_handle(
	          file_io_handle,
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

	result = hibr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with empty block
	 */
	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = hibr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with valid signature in open handle
	 */
	empty_block[ 8192 - 512 ]     = 'h';
	empty_block[ 8192 - 512 + 1 ] = 'i';
	empty_block[ 8192 - 512 + 2 ] = 'b';
	empty_block[ 8192 - 512 + 3 ] = 'r';

	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = hibr_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with unopened memory range handle
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_check_file_signature_file_io_handle(
	          file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with unopened memory range handle too small
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 1,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_check_file_signature_file_io_handle(
	          file_io_handle,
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

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check file signature with unopened file handle that cannot open
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_file_set_name(
	          file_io_handle,
	          "hibr_test_nonexistent_file.tmp",
	          31,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_check_file_signature_file_io_handle(
	          file_io_handle,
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

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = hibr_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	HIBR_TEST_RUN(
	 "libhibr_get_version",
	 hibr_test_get_version );

	HIBR_TEST_RUN(
	 "libhibr_get_access_flags_read",
	 hibr_test_get_access_flags_read );

	HIBR_TEST_RUN(
	 "libhibr_get_access_flags_read_write",
	 hibr_test_get_access_flags_read_write );

	HIBR_TEST_RUN(
	 "libhibr_get_access_flags_write",
	 hibr_test_get_access_flags_write );

	HIBR_TEST_RUN(
	 "libhibr_get_codepage",
	 hibr_test_get_codepage );

	HIBR_TEST_RUN(
	 "libhibr_set_codepage",
	 hibr_test_set_codepage );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	HIBR_TEST_RUN_WITH_ARGS(
	 "libhibr_check_file_signature",
	 hibr_test_check_file_signature,
	 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	HIBR_TEST_RUN_WITH_ARGS(
	 "libhibr_check_file_signature_wide",
	 hibr_test_check_file_signature_wide,
	 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	HIBR_TEST_RUN_WITH_ARGS(
	 "libhibr_check_file_signature_file_io_handle",
	 hibr_test_check_file_signature_file_io_handle,
	 source );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

