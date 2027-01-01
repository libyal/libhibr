/*
 * Tools signal functions test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "hibr_test_function_hooks.h"
#include "hibr_test_libcerror.h"
#include "hibr_test_macros.h"
#include "hibr_test_unused.h"

#include "../hibrtools/hibrtools_signal.h"

void hibr_test_tools_signal_handler_function(
      hibrtools_signal_t signal HIBR_TEST_ATTRIBUTE_UNUSED )
{
	HIBR_TEST_UNREFERENCED_PARAMETER( signal )
}

#if defined( WINAPI )

/* Tests the hibrtools_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_signal_handler(
     void )
{
	BOOL result = 0;

	/* Test regular cases
	 */
	result = hibrtools_signal_handler(
	          CTRL_C_EVENT );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) TRUE );

	result = hibrtools_signal_handler(
	          CTRL_LOGOFF_EVENT );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) FALSE );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( WINAPI ) */

/* Tests the hibrtools_signal_attach function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_signal_attach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = hibrtools_signal_attach(
	          hibr_test_tools_signal_handler_function,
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
	result = hibrtools_signal_attach(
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

#if !defined( WINAPI ) && defined( HAVE_HIBR_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	hibr_test_signal_attempts_before_fail = 0;

	result = hibrtools_signal_attach(
	          hibr_test_tools_signal_handler_function,
	          &error );

	if( hibr_test_signal_attempts_before_fail != -1 )
	{
		hibr_test_signal_attempts_before_fail = -1;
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
#endif /* !defined( WINAPI ) && defined( HAVE_HIBR_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the hibrtools_signal_detach function
 * Returns 1 if successful or 0 if not
 */
int hibr_test_tools_signal_detach(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = hibrtools_signal_detach(
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && defined( HAVE_HIBR_TEST_FUNCTION_HOOKS )
	/* Test error cases with the signal function failing
	 */
	hibr_test_signal_attempts_before_fail = 0;

	result = hibrtools_signal_detach(
	          &error );

	if( hibr_test_signal_attempts_before_fail != -1 )
	{
		hibr_test_signal_attempts_before_fail = -1;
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
	/* Restore the default signal handler
	 */
	result = hibrtools_signal_detach(
	          &error );

	HIBR_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	HIBR_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* !defined( WINAPI ) && defined( HAVE_HIBR_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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

#if defined( WINAPI )

	HIBR_TEST_RUN(
	 "hibrtools_signal_handler",
	 hibr_test_tools_signal_handler );

#endif /* defined( WINAPI ) */

	HIBR_TEST_RUN(
	 "hibrtools_signal_attach",
	 hibr_test_tools_signal_attach );

	HIBR_TEST_RUN(
	 "hibrtools_signal_detach",
	 hibr_test_tools_signal_detach );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
