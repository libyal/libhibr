/*
 * Tools getopt functions test program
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

#include "hibr_test_macros.h"
#include "hibr_test_unused.h"

#include "../hibrtools/hibrtools_getopt.h"

/* The test options used by the tests
 */
static const hibrtools_option_t hibr_test_tools_getopt_options[] =
{
	{ 'a', "argument_with_long_name_one", "First option with a long argument name for wrapping" },
	{ 'b', "argument_with_long_name_two", "Second option with a long argument name for wrapping" },
	{ 'c', "codepage", "The ASCII codepage" },
	{ 'h', NULL, "Print the usage information" },
	{ 'V', NULL, "Print version" },
	{ 0, "source", "The source hibernation file" },
	{ 'v', NULL, NULL }
};

/* Tests the hibrtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = hibrtools_getopt_get_options_string(
	          hibr_test_tools_getopt_options,
	          7,
	          options_string,
	          16 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	HIBR_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 8 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "a:b:c:hV" ),
	                  8 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = hibrtools_getopt_get_options_string(
	          hibr_test_tools_getopt_options,
	          0,
	          options_string,
	          16 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = hibrtools_getopt_get_options_string(
	          NULL,
	          7,
	          options_string,
	          16 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = hibrtools_getopt_get_options_string(
	          hibr_test_tools_getopt_options,
	          7,
	          NULL,
	          16 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = hibrtools_getopt_get_options_string(
	          hibr_test_tools_getopt_options,
	          7,
	          options_string,
	          0 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = hibrtools_getopt_get_options_string(
	          hibr_test_tools_getopt_options,
	          7,
	          options_string,
	          1 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = hibrtools_getopt_get_options_string(
	          hibr_test_tools_getopt_options,
	          7,
	          options_string,
	          8 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the hibrtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int compare_result  = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	hibrtools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	hibrtools_getopt_wrapped_fprint(
	 stdout,
	 0,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	hibrtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 -1,
	 "",
	 "The quick brown fox",
	 19 );

	hibrtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 20,
	 "",
	 "The quick brown fox",
	 19 );

	hibrtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	hibrtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	hibrtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_getopt.log" ),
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

	compare_result = narrow_string_compare(
	                  buffer,
	                  "The quick brown fox",
	                  19 );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 20 ]",
	 (uint8_t) buffer[ 20 ],
	 (uint8_t) '\n' );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	HIBR_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping text with indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	hibrtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_getopt.log" ),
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

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 17 ]",
	 (uint8_t) buffer[ 17 ],
	 (uint8_t) '\t' );

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 18 ]",
	 (uint8_t) buffer[ 18 ],
	 (uint8_t) ' ' );

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 21 ]",
	 (uint8_t) buffer[ 21 ],
	 (uint8_t) ' ' );

	HIBR_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 22 ]",
	 (uint8_t) buffer[ 22 ],
	 (uint8_t) 'f' );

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

/* Tests the hibrtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 1024 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	void *memset_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	hibrtools_getopt_usage_fprint(
	 NULL,
	 "hibrtest",
	 "Test description",
	 hibr_test_tools_getopt_options,
	 7 );

	hibrtools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 hibr_test_tools_getopt_options,
	 7 );

	hibrtools_getopt_usage_fprint(
	 stdout,
	 "hibrtest",
	 "Test description",
	 NULL,
	 7 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	hibrtools_getopt_usage_fprint(
	 file_stream,
	 "hibrtest",
	 "Test description",
	 hibr_test_tools_getopt_options,
	 7 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memset_result = memory_set(
	                 buffer,
	                 0,
	                 sizeof( buffer ) );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	HIBR_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 read_count );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "codepage",
	                 read_count );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 read_count );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing usage without description
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "hibr_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	HIBR_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	hibrtools_getopt_usage_fprint(
	 file_stream,
	 "hibrtest",
	 NULL,
	 hibr_test_tools_getopt_options,
	 7 );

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
	 "hibrtools_getopt_get_options_string",
	 hibr_test_tools_getopt_get_options_string );

	HIBR_TEST_RUN(
	 "hibrtools_getopt_wrapped_fprint",
	 hibr_test_tools_getopt_wrapped_fprint );

	HIBR_TEST_RUN(
	 "hibrtools_getopt_usage_fprint",
	 hibr_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
