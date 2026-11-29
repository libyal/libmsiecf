/*
 * Library property_type type test program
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

#include "msiecf_test_libcerror.h"
#include "msiecf_test_libmsiecf.h"
#include "msiecf_test_macros.h"
#include "msiecf_test_memory.h"
#include "msiecf_test_unused.h"

#include "../libmsiecf/libmsiecf_property_type.h"

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

extern libmsiecf_property_type_t libmsiecf_visited_url_properties[];

/* Tests the libmsiecf_property_types_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_property_types_get_identifier(
     void )
{
	const char *string = NULL;
	int result         = 0;

	/* Test regular cases
	 */
	string = libmsiecf_property_types_get_identifier(
	          libmsiecf_visited_url_properties,
	          0x0010,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "",
	          1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_types_get_identifier(
	          libmsiecf_visited_url_properties,
	          0x0015,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "",
	          1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_types_get_identifier(
	          libmsiecf_visited_url_properties,
	          0x0016,
	          0x001f );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "",
	          1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_types_get_identifier(
	          libmsiecf_visited_url_properties,
	          0x1234,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "_UNKNOWN_",
	          10 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libmsiecf_property_type_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_property_type_get_identifier(
     void )
{
	const char *string             = NULL;
	const uint8_t class_identifier = 0x20;
	int result                     = 0;

	/* Test regular cases
	 */
	string = libmsiecf_property_type_get_identifier(
	          NULL,
	          0x0010,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "",
	          1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_identifier(
	          NULL,
	          0x0015,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "",
	          1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_identifier(
	          NULL,
	          0x0016,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "",
	          1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_identifier(
	          NULL,
	          0x0016,
	          0x001f );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "",
	          1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_identifier(
	          NULL,
	          0x1234,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "_UNKNOWN_",
	          10 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_identifier(
	          &class_identifier,
	          0x0010,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "_UNKNOWN_",
	          10 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libmsiecf_property_types_get_description function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_property_types_get_description(
     void )
{
	const char *string = NULL;
	int result         = 0;

	/* Test regular cases
	 */
	string = libmsiecf_property_types_get_description(
	          libmsiecf_visited_url_properties,
	          0x0010,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Page title",
	          11 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_types_get_description(
	          libmsiecf_visited_url_properties,
	          0x0015,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Favicon URI",
	          12 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_types_get_description(
	          libmsiecf_visited_url_properties,
	          0x0016,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "File URI",
	          9 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_types_get_description(
	          libmsiecf_visited_url_properties,
	          0x1234,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Unknown",
	          8 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libmsiecf_property_type_get_description function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_property_type_get_description(
     void )
{
	const char *string             = NULL;
	const uint8_t class_identifier = 0x20;
	int result                     = 0;

	/* Test regular cases
	 */
	string = libmsiecf_property_type_get_description(
	          NULL,
	          0x0010,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Page title",
	          11 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_description(
	          NULL,
	          0x0015,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Favicon URI",
	          12 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_description(
	          NULL,
	          0x0016,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "File URI",
	          9 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_description(
	          NULL,
	          0x0016,
	          0x001f );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "File URI",
	          9 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_description(
	          NULL,
	          0x1234,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Unknown",
	          8 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_description(
	          NULL,
	          0x0010,
	          0x101f );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Unknown",
	          8 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libmsiecf_property_type_get_description(
	          &class_identifier,
	          0x0010,
	          0x001e );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Unknown",
	          8 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc MSIECF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] MSIECF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc MSIECF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] MSIECF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	MSIECF_TEST_UNREFERENCED_PARAMETER( argc )
	MSIECF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

	MSIECF_TEST_RUN(
	 "libmsiecf_property_types_get_identifier",
	 msiecf_test_property_types_get_identifier );

	MSIECF_TEST_RUN(
	 "libmsiecf_property_type_get_identifier",
	 msiecf_test_property_type_get_identifier );

	MSIECF_TEST_RUN(
	 "libmsiecf_property_types_get_description",
	 msiecf_test_property_types_get_description );

	MSIECF_TEST_RUN(
	 "libmsiecf_property_type_get_description",
	 msiecf_test_property_type_get_description );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */
}
