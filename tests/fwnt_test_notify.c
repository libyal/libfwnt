/*
 * Library notification functions test program
 *
 * Copyright (C) 2009-2027, Joachim Metz <joachim.metz@gmail.com>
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

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define FWNT_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( FWNT_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FWNT_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fwnt_test_libcerror.h"
#include "fwnt_test_libfwnt.h"
#include "fwnt_test_macros.h"
#include "fwnt_test_unused.h"

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ ) && !defined( LIBFWNT_DLL_IMPORT )
#define HAVE_FWNT_TEST_FUNCTION_HOOK	1
#endif

#if defined( HAVE_FWNT_TEST_FUNCTION_HOOK )

static int (*fwnt_test_real_fclose)( FILE * ) = NULL;
int fwnt_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing error cases
 * Returns 0 if successful or EOF on error
 */
int fclose(
     FILE *stream )
{
	int result = 0;

	if( fwnt_test_real_fclose == NULL )
	{
		fwnt_test_real_fclose = dlsym(
		                         RTLD_NEXT,
		                         "fclose" );

		if( fwnt_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( fwnt_test_fclose_attempts_before_fail == 0 )
	{
		fwnt_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( fwnt_test_fclose_attempts_before_fail > 0 )
	{
		fwnt_test_fclose_attempts_before_fail--;
	}
	result = fwnt_test_real_fclose(
	          stream );

	return( result );
}

#endif /* defined( HAVE_FWNT_TEST_FUNCTION_HOOK ) */

/* Tests the libfwnt_notify_set_verbose function
 * Returns 1 if successful or 0 if not
 */
int fwnt_test_notify_set_verbose(
     void )
{
	/* Test invocation of function only
	 */
	libfwnt_notify_set_verbose(
	 0 );

	return( 1 );
}

/* Tests the libfwnt_notify_set_stream function
 * Returns 1 if successful or 0 if not
 */
int fwnt_test_notify_set_stream(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfwnt_notify_set_stream(
	          NULL,
	          &error );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWNT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FWNT_TEST_FUNCTION_HOOK )

	/* Test error cases
	 */
	result = libfwnt_notify_stream_open(
	          "notify_stream.log",
	          &error );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWNT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fwnt_test_fclose_attempts_before_fail = 0;

	result = libfwnt_notify_set_stream(
	          NULL,
	          &error );

	if( fwnt_test_fclose_attempts_before_fail != -1 )
	{
		fwnt_test_fclose_attempts_before_fail = -1;
	}
	else
	{
		FWNT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FWNT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Close the stream left open by the failed close attempt
	 */
	result = libfwnt_notify_stream_close(
	          &error );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FWNT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_FWNT_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
#if defined( HAVE_FWNT_TEST_FUNCTION_HOOK )
	fwnt_test_fclose_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfwnt_notify_stream_open function
 * Returns 1 if successful or 0 if not
 */
int fwnt_test_notify_stream_open(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfwnt_notify_stream_open(
	          "notify_stream.log",
	          &error );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWNT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfwnt_notify_stream_open(
	          NULL,
	          &error );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfwnt_notify_stream_close(
	          &error );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FWNT_TEST_ASSERT_IS_NULL(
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

/* Tests the libfwnt_notify_stream_close function
 * Returns 1 if successful or 0 if not
 */
int fwnt_test_notify_stream_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfwnt_notify_stream_close(
	          &error );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FWNT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_FWNT_TEST_FUNCTION_HOOK )

	/* Test error cases
	 */
	result = libfwnt_notify_stream_open(
	          "notify_stream.log",
	          &error );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FWNT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fwnt_test_fclose_attempts_before_fail = 0;

	result = libfwnt_notify_stream_close(
	          &error );

	if( fwnt_test_fclose_attempts_before_fail != -1 )
	{
		fwnt_test_fclose_attempts_before_fail = -1;
	}
	else
	{
		FWNT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FWNT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Close the stream left open by the failed close attempt
	 */
	result = libfwnt_notify_stream_close(
	          &error );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FWNT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_FWNT_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
#if defined( HAVE_FWNT_TEST_FUNCTION_HOOK )
	fwnt_test_fclose_attempts_before_fail = -1;
#endif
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
     int argc FWNT_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FWNT_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FWNT_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FWNT_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FWNT_TEST_UNREFERENCED_PARAMETER( argc )
	FWNT_TEST_UNREFERENCED_PARAMETER( argv )

	FWNT_TEST_RUN(
	 "libfwnt_notify_set_verbose",
	 fwnt_test_notify_set_verbose );

	FWNT_TEST_RUN(
	 "libfwnt_notify_set_stream",
	 fwnt_test_notify_set_stream );

	FWNT_TEST_RUN(
	 "libfwnt_notify_stream_open",
	 fwnt_test_notify_stream_open );

	FWNT_TEST_RUN(
	 "libfwnt_notify_stream_close",
	 fwnt_test_notify_stream_close );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
