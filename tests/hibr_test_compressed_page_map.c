/*
 * Library compressed_page_map type test program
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
#include "hibr_test_libclocale.h"
#include "hibr_test_libhibr.h"
#include "hibr_test_libuna.h"
#include "hibr_test_macros.h"
#include "hibr_test_memory.h"
#include "hibr_test_unused.h"

#include "../libhibr/hibr_compressed_page_map.h"
#include "../libhibr/libhibr_compressed_page_map.h"
#include "../libhibr/libhibr_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBHIBR_DLL_IMPORT )

/* Tests the libhibr_compressed_page_map_initialize function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_compressed_page_map_initialize(
     void )
{
	libcerror_error_t *error                           = NULL;
	libhibr_compressed_page_map_t *compressed_page_map = NULL;
	int result                                         = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests                    = 1;
	int number_of_memset_fail_tests                    = 1;
	int test_number                                    = 0;
#endif

	/* Test regular cases
	 */
	result = libhibr_compressed_page_map_initialize(
	          &compressed_page_map,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_page_map",
	 compressed_page_map );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_compressed_page_map_free(
	          &compressed_page_map,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "compressed_page_map",
	 compressed_page_map );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libhibr_compressed_page_map_initialize(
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

	compressed_page_map = (libhibr_compressed_page_map_t *) 0x12345678UL;

	result = libhibr_compressed_page_map_initialize(
	          &compressed_page_map,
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

	compressed_page_map = NULL;

#if defined( HAVE_HIBR_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libhibr_compressed_page_map_initialize with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = libhibr_compressed_page_map_initialize(
		          &compressed_page_map,
		          &error );

		if( hibr_test_malloc_attempts_before_fail != -1 )
		{
			hibr_test_malloc_attempts_before_fail = -1;

			if( compressed_page_map != NULL )
			{
				libhibr_compressed_page_map_free(
				 &compressed_page_map,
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
			 "compressed_page_map",
			 compressed_page_map );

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
		/* Test libhibr_compressed_page_map_initialize with memset failing
		 */
		hibr_test_memset_attempts_before_fail = test_number;

		result = libhibr_compressed_page_map_initialize(
		          &compressed_page_map,
		          &error );

		if( hibr_test_memset_attempts_before_fail != -1 )
		{
			hibr_test_memset_attempts_before_fail = -1;

			if( compressed_page_map != NULL )
			{
				libhibr_compressed_page_map_free(
				 &compressed_page_map,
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
			 "compressed_page_map",
			 compressed_page_map );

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
	if( compressed_page_map != NULL )
	{
		libhibr_compressed_page_map_free(
		 &compressed_page_map,
		 NULL );
	}
	return( 0 );
}

/* Tests the libhibr_compressed_page_map_free function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_compressed_page_map_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libhibr_compressed_page_map_free(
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

/* Tests the libhibr_compressed_page_map_read_data function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_compressed_page_map_read_data(
      void )
{
	uint8_t page_data[ 16 ];

	libhibr_compressed_page_map_t *compressed_page_map  = NULL;
	libhibr_io_handle_t *io_handle                      = NULL;
	libcerror_error_t *error                            = NULL;
	void *memset_result                                 = NULL;
	int result                                          = 0;

	/* Test error cases
	 */
	result = libhibr_compressed_page_map_read_data(
	          NULL,
	          NULL,
	          NULL,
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

	result = libhibr_compressed_page_map_initialize(
	          &compressed_page_map,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_page_map",
	 compressed_page_map );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_compressed_page_map_read_data(
	          compressed_page_map,
	          NULL,
	          NULL,
	          16,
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

	result = libhibr_compressed_page_map_read_data(
	          compressed_page_map,
	          io_handle,
	          NULL,
	          16,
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

	memset_result = memory_set(
	                 page_data,
	                 0,
	                 sizeof( page_data ) );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	io_handle->file_type = LIBHIBR_FILE_TYPE_WINDOWS_XP_32BIT;

	result = libhibr_compressed_page_map_read_data(
	          compressed_page_map,
	          io_handle,
	          NULL,
	          16,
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

	result = libhibr_compressed_page_map_read_data(
	          compressed_page_map,
	          io_handle,
	          page_data,
	          15,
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
	io_handle->file_type = LIBHIBR_FILE_TYPE_WINDOWS_XP_32BIT;

	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_compressed_page_map_header_winxp_sp3_32bit_t *) page_data )->next_page_number,
	 42 );

	result = libhibr_compressed_page_map_read_data(
	          compressed_page_map,
	          io_handle,
	          page_data,
	          sizeof( page_data ),
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_UINT64(
	 "next_page_number",
	 compressed_page_map->next_page_number,
	 (uint64_t) 42 );

	io_handle->file_type = LIBHIBR_FILE_TYPE_WINDOWS_7_64BIT;

	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_compressed_page_map_header_win7_sp1_64bit_t *) page_data )->next_page_number,
	 7 );

	result = libhibr_compressed_page_map_read_data(
	          compressed_page_map,
	          io_handle,
	          page_data,
	          sizeof( page_data ),
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_UINT64(
	 "next_page_number",
	 compressed_page_map->next_page_number,
	 (uint64_t) 7 );

	/* Test error cases
	 */
	io_handle->file_type = LIBHIBR_FILE_TYPE_WINDOWS_XP_64BIT;

	result = libhibr_compressed_page_map_read_data(
	          compressed_page_map,
	          io_handle,
	          page_data,
	          sizeof( page_data ),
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
	result = libhibr_compressed_page_map_free(
	          &compressed_page_map,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "compressed_page_map",
	 compressed_page_map );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( compressed_page_map != NULL )
	{
		libhibr_compressed_page_map_free(
		 &compressed_page_map,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libhibr_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libhibr_compressed_page_map_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_compressed_page_map_read_file_io_handle(
      void )
{
	uint8_t page_data[ 4096 ];

	libhibr_compressed_page_map_t *compressed_page_map = NULL;
	libhibr_io_handle_t *io_handle                     = NULL;
	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	void *memset_result                                = NULL;
	int result                                         = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests                    = 1;
	int test_number                                    = 0;
#endif

	/* Test error cases
	 */
	result = libhibr_compressed_page_map_read_file_io_handle(
	          NULL,
	          NULL,
	          NULL,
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

	result = libhibr_compressed_page_map_initialize(
	          &compressed_page_map,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_page_map",
	 compressed_page_map );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_compressed_page_map_read_file_io_handle(
	          compressed_page_map,
	          NULL,
	          NULL,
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

	io_handle->page_size = 0;

	result = libhibr_compressed_page_map_read_file_io_handle(
	          compressed_page_map,
	          io_handle,
	          NULL,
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

	io_handle->page_size = MEMORY_MAXIMUM_ALLOCATION_SIZE + 1;

	result = libhibr_compressed_page_map_read_file_io_handle(
	          compressed_page_map,
	          io_handle,
	          NULL,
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

	io_handle->page_size = 4096;

	/* Test regular cases
	 */
	memset_result = memory_set(
	                 page_data,
	                 0,
	                 sizeof( page_data ) );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	io_handle->file_type = LIBHIBR_FILE_TYPE_WINDOWS_XP_32BIT;

	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_compressed_page_map_header_winxp_sp3_32bit_t *) page_data )->next_page_number,
	 42 );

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

	result = libhibr_compressed_page_map_read_file_io_handle(
	          compressed_page_map,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_UINT64(
	 "next_page_number",
	 compressed_page_map->next_page_number,
	 (uint64_t) 42 );

	/* Test error cases
	 */
	io_handle->file_type = LIBHIBR_FILE_TYPE_UNDEFINED;

	result = libhibr_compressed_page_map_read_file_io_handle(
	          compressed_page_map,
	          io_handle,
	          file_io_handle,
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

	io_handle->file_type = LIBHIBR_FILE_TYPE_WINDOWS_XP_32BIT;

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

	result = libhibr_compressed_page_map_read_file_io_handle(
	          compressed_page_map,
	          io_handle,
	          file_io_handle,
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

	result = libhibr_compressed_page_map_read_file_io_handle(
	          compressed_page_map,
	          io_handle,
	          file_io_handle,
	          sizeof( page_data ),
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
		/* Test libhibr_compressed_page_map_read_file_io_handle with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = libhibr_compressed_page_map_read_file_io_handle(
		          compressed_page_map,
		          io_handle,
		          file_io_handle,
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

	result = libhibr_compressed_page_map_free(
	          &compressed_page_map,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "compressed_page_map",
	 compressed_page_map );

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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( compressed_page_map != NULL )
	{
		libhibr_compressed_page_map_free(
		 &compressed_page_map,
		 NULL );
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
	 "libhibr_compressed_page_map_initialize",
	 hibr_test_compressed_page_map_initialize );

	HIBR_TEST_RUN(
	 "libhibr_compressed_page_map_free",
	 hibr_test_compressed_page_map_free );

	HIBR_TEST_RUN(
	 "libhibr_compressed_page_map_read_data",
	 hibr_test_compressed_page_map_read_data );

	HIBR_TEST_RUN(
	 "libhibr_compressed_page_map_read_file_io_handle",
	 hibr_test_compressed_page_map_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBHIBR_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

