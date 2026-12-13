/*
 * Library compressed_page_data type test program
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

#include "../libhibr/hibr_compressed_page_data.h"
#include "../libhibr/libhibr_compressed_page_data.h"

#if defined( __GNUC__ ) && !defined( LIBHIBR_DLL_IMPORT )

/* Tests the libhibr_compressed_page_data_initialize function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_compressed_page_data_initialize(
     void )
{
	libcerror_error_t *error                             = NULL;
	libhibr_compressed_page_data_t *compressed_page_data = NULL;
	int result                                           = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests                      = 1;
	int number_of_memset_fail_tests                      = 1;
	int test_number                                      = 0;
#endif

	/* Test regular cases
	 */
	result = libhibr_compressed_page_data_initialize(
	          &compressed_page_data,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_page_data",
	 compressed_page_data );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_compressed_page_data_free(
	          &compressed_page_data,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "compressed_page_data",
	 compressed_page_data );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libhibr_compressed_page_data_initialize(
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

	compressed_page_data = (libhibr_compressed_page_data_t *) 0x12345678UL;

	result = libhibr_compressed_page_data_initialize(
	          &compressed_page_data,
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

	compressed_page_data = NULL;

#if defined( HAVE_HIBR_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libhibr_compressed_page_data_initialize with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = libhibr_compressed_page_data_initialize(
		          &compressed_page_data,
		          &error );

		if( hibr_test_malloc_attempts_before_fail != -1 )
		{
			hibr_test_malloc_attempts_before_fail = -1;

			if( compressed_page_data != NULL )
			{
				libhibr_compressed_page_data_free(
				 &compressed_page_data,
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
			 "compressed_page_data",
			 compressed_page_data );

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
		/* Test libhibr_compressed_page_data_initialize with memset failing
		 */
		hibr_test_memset_attempts_before_fail = test_number;

		result = libhibr_compressed_page_data_initialize(
		          &compressed_page_data,
		          &error );

		if( hibr_test_memset_attempts_before_fail != -1 )
		{
			hibr_test_memset_attempts_before_fail = -1;

			if( compressed_page_data != NULL )
			{
				libhibr_compressed_page_data_free(
				 &compressed_page_data,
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
			 "compressed_page_data",
			 compressed_page_data );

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
	if( compressed_page_data != NULL )
	{
		libhibr_compressed_page_data_free(
		 &compressed_page_data,
		 NULL );
	}
	return( 0 );
}

/* Tests the libhibr_compressed_page_data_free function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_compressed_page_data_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libhibr_compressed_page_data_free(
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

/* Tests the libhibr_compressed_page_data_read_header function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_compressed_page_data_read_header(
      void )
{
	uint8_t fixture[ 4640 ];

	libhibr_compressed_page_data_t *compressed_page_data  = NULL;
	libbfio_handle_t *file_io_handle                      = NULL;
	libcerror_error_t *error                              = NULL;
	int result                                            = 0;

	/* Test error cases
	 */
	result = libhibr_compressed_page_data_read_header(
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

	result = libhibr_compressed_page_data_initialize(
	          &compressed_page_data,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_page_data",
	 compressed_page_data );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_compressed_page_data_read_header(
	          compressed_page_data,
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

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "number_of_pages",
	 compressed_page_data->number_of_pages,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_size",
	 compressed_page_data->compressed_data_size,
	 (size_t) 4608 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "padding_size",
	 compressed_page_data->padding_size,
	 (size_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 compressed_page_data->data_size,
	 (size_t) 4096 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "data",
	 compressed_page_data->data );

	/* Test non-zero alignment padding
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_compressed_page_data_header_t *) fixture )->compressed_data_size,
	 (uint32_t) ( ( 5 - 1 ) << 2 ) );

	result = libhibr_compressed_page_data_read_header(
	          compressed_page_data,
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

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_size",
	 compressed_page_data->compressed_data_size,
	 (size_t) 5 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "padding_size",
	 compressed_page_data->padding_size,
	 (size_t) 3 );

	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_compressed_page_data_header_t *) fixture )->compressed_data_size,
	 (uint32_t) ( ( 4608 - 1 ) << 2 ) );

	/* Test signature mismatch
	 */
	( (hibr_compressed_page_data_header_t *) fixture )->signature[ 0 ] = 0x00;

	result = libhibr_compressed_page_data_read_header(
	          compressed_page_data,
	          file_io_handle,
	          0,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (hibr_compressed_page_data_header_t *) fixture )->signature[ 0 ] = 0x81;

	/* Test error cases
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

	result = hibr_test_open_file_io_handle(
	          &file_io_handle,
	          fixture,
	          16,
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

	result = libhibr_compressed_page_data_read_header(
	          compressed_page_data,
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

	result = libhibr_compressed_page_data_read_header(
	          compressed_page_data,
	          file_io_handle,
	          sizeof( fixture ),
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

	result = libhibr_compressed_page_data_free(
	          &compressed_page_data,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "compressed_page_data",
	 compressed_page_data );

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
	if( compressed_page_data != NULL )
	{
		libhibr_compressed_page_data_free(
		 &compressed_page_data,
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

/* Tests the libhibr_compressed_page_data_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_compressed_page_data_read_file_io_handle(
      void )
{
	uint8_t fixture[ 9280 ];

	libhibr_compressed_page_data_t *compressed_page_data = NULL;
	libbfio_handle_t *file_io_handle                     = NULL;
	libcerror_error_t *error                             = NULL;
	size_t data_iterator                                 = 0;
	int result                                           = 0;

#if defined( HAVE_HIBR_TEST_MEMORY )
	int number_of_malloc_fail_tests                      = 2;
	int test_number                                      = 0;
#endif

	/* Test error cases
	 */
	result = libhibr_compressed_page_data_read_file_io_handle(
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

	result = hibr_test_create_compressed_page_data_fixture(
	          &( fixture[ 4640 ] ),
	          4640,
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

	result = libhibr_compressed_page_data_initialize(
	          &compressed_page_data,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "compressed_page_data",
	 compressed_page_data );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libhibr_compressed_page_data_read_file_io_handle(
	          compressed_page_data,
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

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "number_of_pages",
	 compressed_page_data->number_of_pages,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "compressed_data_size",
	 compressed_page_data->compressed_data_size,
	 (size_t) 4608 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "padding_size",
	 compressed_page_data->padding_size,
	 (size_t) 0 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 compressed_page_data->data_size,
	 (size_t) 4096 );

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
	result = libhibr_compressed_page_data_read_file_io_handle(
	          compressed_page_data,
	          file_io_handle,
	          4640,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "number_of_pages",
	 compressed_page_data->number_of_pages,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 compressed_page_data->data_size,
	 (size_t) 4096 );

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
	/* Test error cases
	 */
	( (hibr_compressed_page_data_header_t *) fixture )->signature[ 0 ] = 0x00;

	result = libhibr_compressed_page_data_read_file_io_handle(
	          compressed_page_data,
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

	( (hibr_compressed_page_data_header_t *) fixture )->signature[ 0 ] = 0x81;

	/* Test decompression failure with truncated compressed data size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_compressed_page_data_header_t *) fixture )->compressed_data_size,
	 (uint32_t) 0 );

	result = libhibr_compressed_page_data_read_file_io_handle(
	          compressed_page_data,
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

	byte_stream_copy_from_uint32_little_endian(
	 ( (hibr_compressed_page_data_header_t *) fixture )->compressed_data_size,
	 (uint32_t) ( ( 4608 - 1 ) << 2 ) );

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

	result = libhibr_compressed_page_data_read_file_io_handle(
	          compressed_page_data,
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
		/* Test libhibr_compressed_page_data_read_file_io_handle with malloc failing
		 */
		hibr_test_malloc_attempts_before_fail = test_number;

		result = libhibr_compressed_page_data_read_file_io_handle(
		          compressed_page_data,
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

	result = libhibr_compressed_page_data_free(
	          &compressed_page_data,
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "compressed_page_data",
	 compressed_page_data );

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
	if( compressed_page_data != NULL )
	{
		libhibr_compressed_page_data_free(
		 &compressed_page_data,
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
	 "libhibr_compressed_page_data_initialize",
	 hibr_test_compressed_page_data_initialize );

	HIBR_TEST_RUN(
	 "libhibr_compressed_page_data_free",
	 hibr_test_compressed_page_data_free );

	HIBR_TEST_RUN(
	 "libhibr_compressed_page_data_read_header",
	 hibr_test_compressed_page_data_read_header );

	HIBR_TEST_RUN(
	 "libhibr_compressed_page_data_read_file_io_handle",
	 hibr_test_compressed_page_data_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBHIBR_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

