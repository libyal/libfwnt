/*
 * Library locale identifier functions test program
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fwnt_test_libfwnt.h"
#include "fwnt_test_macros.h"
#include "fwnt_test_unused.h"

#include "../libfwnt/libfwnt_locale_identifier.h"

/* Tests the libfwnt_locale_identifier_language_tag_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int fwnt_test_locale_identifier_language_tag_get_identifier(
     void )
{
	const char *identifier = NULL;
	int result             = 0;

	/* Test known language tags
	 */
	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              0x0001 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "ar",
	          2 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              0x0009 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "en",
	          2 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              0x0004 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "zh-Hans",
	          7 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              0x0086 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "qut",
	          3 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              0x0409 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "en-US",
	          5 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              0x0809 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "en-GB",
	          5 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              0x7804 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "zh",
	          2 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test unknown language tags
	 */
	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              0x0000 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "_UNKNOWN_",
	          9 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              0x0400 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "_UNKNOWN_",
	          9 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	identifier = libfwnt_locale_identifier_language_tag_get_identifier(
	              (uint16_t) -1 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "identifier",
	 identifier );

	result = narrow_string_compare(
	          identifier,
	          "_UNKNOWN_",
	          9 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFWNT_DLL_IMPORT )

/* Tests the libfwnt_locale_identifier_language_tag_get_description function
 * Returns 1 if successful or 0 if not
 */
int fwnt_test_locale_identifier_language_tag_get_description(
     void )
{
	const char *description = NULL;
	int result              = 0;

	/* Test known language tags
	 */
	description = libfwnt_locale_identifier_language_tag_get_description(
	               0x0001 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Arabic",
	          6 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwnt_locale_identifier_language_tag_get_description(
	               0x0086 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "",
	          0 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwnt_locale_identifier_language_tag_get_description(
	               0x0409 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "English, United States",
	          21 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test unknown language tags
	 */
	description = libfwnt_locale_identifier_language_tag_get_description(
	               0x0000 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          7 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = libfwnt_locale_identifier_language_tag_get_description(
	               (uint16_t) -1 );

	FWNT_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          7 );

	FWNT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFWNT_DLL_IMPORT ) */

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
	 "libfwnt_locale_identifier_language_tag_get_identifier",
	 fwnt_test_locale_identifier_language_tag_get_identifier );

#if defined( __GNUC__ ) && !defined( LIBFWNT_DLL_IMPORT )

	FWNT_TEST_RUN(
	 "libfwnt_locale_identifier_language_tag_get_description",
	 fwnt_test_locale_identifier_language_tag_get_description );

#endif /* defined( __GNUC__ ) && !defined( LIBFWNT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
