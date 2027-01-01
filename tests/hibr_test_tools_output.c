/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "hibr_test_function_hooks.h"
#include "hibr_test_libcerror.h"
#include "hibr_test_macros.h"
#include "hibr_test_unused.h"

#include "../hibrtools/hibrtools_output.h"

/* Tests the hibrtools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = hibrtools_output_initialize(
	          _IONBF,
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
	result = hibrtools_output_initialize(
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

#if defined( HAVE_HIBR_TEST_FUNCTION_HOOKS ) && !defined( __BORLANDC__ )
	/* Test hibrtools_output_initialize with setvbuf failing on stdout
	 */
	hibr_test_setvbuf_attempts_before_fail = 0;

	result = hibrtools_output_initialize(
	          _IONBF,
	          &error );

	if( hibr_test_setvbuf_attempts_before_fail != -1 )
	{
		hibr_test_setvbuf_attempts_before_fail = -1;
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
	/* Test hibrtools_output_initialize with setvbuf failing on stderr
	 */
	hibr_test_setvbuf_attempts_before_fail = 1;

	result = hibrtools_output_initialize(
	          _IONBF,
	          &error );

	if( hibr_test_setvbuf_attempts_before_fail != -1 )
	{
		hibr_test_setvbuf_attempts_before_fail = -1;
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
#endif /* defined( HAVE_HIBR_TEST_FUNCTION_HOOKS ) && !defined( __BORLANDC__ ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the hibrtools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	hibrtools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	hibrtools_output_copyright_fprint(
	 file_stream );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_output.log" ),
	               FILE_STREAM_OPEN_READ );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	HIBR_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the hibrtools_output_version_fprint and hibrtools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The functions should return without printing anything
	 */
	hibrtools_output_version_fprint(
	 NULL,
	 "hibrtest" );

	hibrtools_output_version_fprint(
	 stdout,
	 NULL );

	hibrtools_output_version_detailed_fprint(
	 NULL,
	 "hibrtest" );

	hibrtools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	hibrtools_output_version_fprint(
	 file_stream,
	 "hibrtest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_output.log" ),
	               FILE_STREAM_OPEN_READ );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	HIBR_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "hibrtest",
	          8 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_output.log" ),
	               FILE_STREAM_OPEN_WRITE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	hibrtools_output_version_detailed_fprint(
	 file_stream,
	 "hibrtest" );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_output.log" ),
	               FILE_STREAM_OPEN_READ );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	HIBR_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "hibrtest",
	          8 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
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
	 "hibrtools_output_initialize",
	 hibr_test_tools_output_initialize );

	HIBR_TEST_RUN(
	 "hibrtools_output_copyright_fprint",
	 hibr_test_tools_output_copyright_fprint );

	HIBR_TEST_RUN(
	 "hibrtools_output_version_fprint",
	 hibr_test_tools_output_version_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
