/*
 * Library io_handle type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "hibr_test_functions.h"
#include "hibr_test_libbfio.h"
#include "hibr_test_libcerror.h"
#include "hibr_test_libfcache.h"
#include "hibr_test_libfdata.h"
#include "hibr_test_libhibr.h"
#include "hibr_test_macros.h"
#include "hibr_test_memory.h"
#include "hibr_test_unused.h"

#include "../libhibr/hibr_memory_image_information.h"
#include "../libhibr/libhibr_compressed_page_data.h"
#include "../libhibr/libhibr_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBHIBR_DLL_IMPORT )

/* Tests the libhibr_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libhibr_io_handle_t *io_handle  = NULL;
	int result                      = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libhibr_io_handle_initialize(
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

	io_handle = (libhibr_io_handle_t *) 0x12345678UL;

	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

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
		/* Test libhibr_io_handle_initialize with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = libhibr_io_handle_initialize(
		          &io_handle,
		          &error );

		if( hibr_test_malloc_attempts_before_fail != -1 )
		{
			hibr_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libhibr_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
		/* Test libhibr_io_handle_initialize with memset failing
		 */
		hibr_test_memset_attempts_before_fail = test_number;

		result = libhibr_io_handle_initialize(
		          &io_handle,
		          &error );

		if( hibr_test_memset_attempts_before_fail != -1 )
		{
			hibr_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libhibr_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
	if( io_handle != NULL )
	{
		libhibr_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libhibr_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libhibr_io_handle_free(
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

/* Tests the libhibr_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_io_handle_clear(
     void )
{
	libcerror_error_t *error       = NULL;
	libhibr_io_handle_t *io_handle = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libhibr_io_handle_clear(
	          io_handle,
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
	result = libhibr_io_handle_clear(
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

#if defined( HAVE_HIBR_TEST_MEMORY )

	/* Test libhibr_io_handle_clear with memset failing
	 */
	hibr_test_memset_attempts_before_fail = 0;

	result = libhibr_io_handle_clear(
	          io_handle,
	          &error );

	if( hibr_test_memset_attempts_before_fail != -1 )
	{
		hibr_test_memset_attempts_before_fail = -1;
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

	/* Clean up
	 */
	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( io_handle != NULL )
	{
		libhibr_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libhibr_io_handle_read_memory_image_information function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_io_handle_read_memory_image_information(
      void )
{
	uint8_t page_data[ 4096 ];

	libhibr_io_handle_t *io_handle   = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	int result                       = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test error cases
	 */
	result = libhibr_io_handle_read_memory_image_information(
	          NULL,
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

	/* Test regular cases
	 */
	memset_result = memory_set(
	                 page_data,
	                 0,
	                 sizeof( page_data ) );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          page_data,
	          sizeof( page_data ),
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

	/* Test the Windows XP 32bit memory image information
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_memory_image_information_winxp_32bit_t *) page_data )->size,
	 sizeof( hibr_memory_image_information_winxp_32bit_t ) );

	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_memory_image_information_winxp_32bit_t *) page_data )->page_size,
	 4096 );

	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_io_handle_read_memory_image_information(
	          io_handle,
	          file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "file_type",
	 io_handle->file_type,
	 LIBHIBR_FILE_TYPE_WINDOWS_XP_32BIT );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "page_size",
	 io_handle->page_size,
	 (size_t) 4096 );

	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the Windows XP 64bit memory image information
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_memory_image_information_winxp_64bit_t *) page_data )->size,
	 sizeof( hibr_memory_image_information_winxp_64bit_t ) );

	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_memory_image_information_winxp_64bit_t *) page_data )->page_size,
	 4096 );

	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_io_handle_read_memory_image_information(
	          io_handle,
	          file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "file_type",
	 io_handle->file_type,
	 LIBHIBR_FILE_TYPE_WINDOWS_XP_64BIT );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "page_size",
	 io_handle->page_size,
	 (size_t) 4096 );

	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the Windows 7 32bit memory image information
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_memory_image_information_win7_32bit_t *) page_data )->size,
	 sizeof( hibr_memory_image_information_win7_32bit_t ) );

	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_memory_image_information_win7_32bit_t *) page_data )->page_size,
	 4096 );

	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_io_handle_read_memory_image_information(
	          io_handle,
	          file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "file_type",
	 io_handle->file_type,
	 LIBHIBR_FILE_TYPE_WINDOWS_7_32BIT );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "page_size",
	 io_handle->page_size,
	 (size_t) 4096 );

	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the Windows 7 64bit memory image information
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_memory_image_information_win7_64bit_t *) page_data )->size,
	 sizeof( hibr_memory_image_information_win7_64bit_t ) );

	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_memory_image_information_win7_64bit_t *) page_data )->page_size,
	 4096 );

	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_io_handle_read_memory_image_information(
	          io_handle,
	          file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "file_type",
	 io_handle->file_type,
	 LIBHIBR_FILE_TYPE_WINDOWS_7_64BIT );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "page_size",
	 io_handle->page_size,
	 (size_t) 4096 );

	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with zero memory image information data size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_memory_image_information_t *) page_data )->size,
	 0 );

	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_io_handle_read_memory_image_information(
	          io_handle,
	          file_io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "file_type",
	 io_handle->file_type,
	 LIBHIBR_FILE_TYPE_UNDEFINED );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "page_size",
	 io_handle->page_size,
	 (size_t) 0 );

	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_io_handle_read_memory_image_information(
	          io_handle,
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

	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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

	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          page_data,
	          2048,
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

	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_io_handle_read_memory_image_information(
	          io_handle,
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

	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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

	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          page_data,
	          sizeof( page_data ),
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

#if defined( HAVE_HIBR_TEST_MEMORY )

	result = libhibr_io_handle_initialize(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libhibr_io_handle_read_memory_image_information with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = libhibr_io_handle_read_memory_image_information(
		          io_handle,
		          file_io_handle,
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
	result = libhibr_io_handle_free(
	          &io_handle,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_HIBR_TEST_MEMORY ) */

	/* Clean up
	 */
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libhibr_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libhibr_io_handle_read_compressed_page_data function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_io_handle_read_compressed_page_data(
      void )
{
	uint8_t fixture[ 4640 ];

	libbfio_handle_t *file_io_handle                     = NULL;
	libcerror_error_t *error                             = NULL;
	libfcache_cache_t *cache                             = NULL;
	libfdata_list_t *list                                = NULL;
	libhibr_compressed_page_data_t *compressed_page_data = NULL;
	intptr_t *element_value                              = NULL;
	size_t data_iterator                                 = 0;
	int element_index                                    = 0;
	int result                                           = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests                      = 1;
	int test_number                                      = 0;
#endif

	/* Test error cases
	 */
	result = libhibr_io_handle_read_compressed_page_data(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          0,
	          (size64_t) SSIZE_MAX + 1,
	          0,
	          0,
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

	/* Test regular cases
	 */
	result = hibr_test_create_compressed_page_data_fixture(
	          fixture,
	          sizeof( fixture ),
	          1,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          fixture,
	          sizeof( fixture ),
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

	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_initialize(
	          &list,
	          NULL,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_list_element_t *, libfdata_cache_t *, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libhibr_io_handle_read_compressed_page_data,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "list",
	 list );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_append_element(
	          list,
	          &element_index,
	          0,
	          0,
	          4096,
	          0,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 0 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdata_list_get_element_value_by_index(
	          list,
	          (intptr_t *) file_io_handle,
	          (libfdata_cache_t *) cache,
	          0,
	          &element_value,
	          0,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "element_value",
	 element_value );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	compressed_page_data = (libhibr_compressed_page_data_t *) element_value;

	HIBR_TEST_ASSERT_EQUAL_INT8(
	 "number_of_pages",
	 compressed_page_data->number_of_pages,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 compressed_page_data->data_size,
	 (size_t) 4096 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_size",
	 compressed_page_data->compressed_data_size,
	 (size_t) 4608 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "padding_size",
	 compressed_page_data->padding_size,
	 (size_t) 0 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 compressed_page_data->data );

	for( data_iterator = 0;
	     data_iterator < 4096;
	     data_iterator++ )
	{
		HIBR_TEST_ASSERT_EQUAL_UINT8(
		 "data",
		 compressed_page_data->data[ data_iterator ],
		 (uint8_t) ( data_iterator & 0xff ) );
	}
	result = libfdata_list_free(
	          &list,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "list",
	 list );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libhibr_io_handle_read_compressed_page_data(
	          NULL,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0,
	          4096,
	          0,
	          0,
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

	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          fixture,
	          132,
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

	result = libhibr_io_handle_read_compressed_page_data(
	          NULL,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0,
	          4096,
	          0,
	          0,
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

	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          fixture,
	          sizeof( fixture ),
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

#if defined( HAVE_HIBR_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libhibr_io_handle_read_compressed_page_data with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = libhibr_io_handle_read_compressed_page_data(
		          NULL,
		          file_io_handle,
		          NULL,
		          NULL,
		          0,
		          0,
		          4096,
		          0,
		          0,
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

	/* Clean up
	 */
	result = libfdata_list_free(
	          &list,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "list",
	 list );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_free(
	          &cache,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( list != NULL )
	{
		libfdata_list_free(
		 &list,
		 NULL );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBHIBR_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBHIBR_DLL_IMPORT )

	HIBR_TEST_RUN(
	 "libhibr_io_handle_initialize",
	 hibr_test_io_handle_initialize );

	HIBR_TEST_RUN(
	 "libhibr_io_handle_free",
	 hibr_test_io_handle_free );

	HIBR_TEST_RUN(
	 "libhibr_io_handle_clear",
	 hibr_test_io_handle_clear );

	HIBR_TEST_RUN(
	 "libhibr_io_handle_read_memory_image_information",
	 hibr_test_io_handle_read_memory_image_information );

	HIBR_TEST_RUN(
	 "libhibr_io_handle_read_compressed_page_data",
	 hibr_test_io_handle_read_compressed_page_data );

#endif /* defined( __GNUC__ ) && !defined( LIBHIBR_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

