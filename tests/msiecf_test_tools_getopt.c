/*
 * Tools getopt functions test program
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
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "msiecf_test_macros.h"
#include "msiecf_test_unused.h"

#include "../msiecftools/msiecftools_getopt.h"

/* Tests the msiecftools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_tools_getopt_wrapped_fprint(
     void )
{
	const char *long_text = \
		"This is a long help description with multiple words and a verylongtokenwithoutanyspacesthatmustbesplit cleanly across lines.";

	FILE *stream = NULL;

	stream = tmpfile();

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	/* Test regular cases
	 */
	msiecftools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "\t",
	 long_text,
	 narrow_string_length(
	  long_text ) );

	msiecftools_getopt_wrapped_fprint(
	 stream,
	 80,
	 10,
	 "",
	 "Short text",
	 10 );

	/* Test error cases
	 */
	msiecftools_getopt_wrapped_fprint(
	 NULL,
	 80,
	 0,
	 "",
	 "Short",
	 5 );

	msiecftools_getopt_wrapped_fprint(
	 stream,
	 0,
	 0,
	 "",
	 "Short",
	 5 );

	msiecftools_getopt_wrapped_fprint(
	 stream,
	 80,
	 -1,
	 "",
	 "Short",
	 5 );

	msiecftools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 NULL,
	 "Short",
	 5 );

	msiecftools_getopt_wrapped_fprint(
	 stream,
	 80,
	 0,
	 "",
	 NULL,
	 5 );

	fclose(
	 stream );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the msiecftools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_tools_getopt_usage_fprint(
     void )
{
	msiecftools_option_t options[ 10 ] = {
		{ 'a', "argument_one_long_name", "first option with a very long description that wraps across 80 columns nicely" },
		{ 'b', "argument_two_long_name", "second option" },
		{ 'c', "argument_three_long_name", "third option" },
		{ 'd', "argument_four_long_name", "fourth option" },
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output" },
		{ 'V', NULL, "print version" },
		{ 'x', NULL, NULL },
		{ 0, "source", "the source file" },
		{ 0, "destination", "the destination file" } };

	FILE *stream = NULL;

	stream = tmpfile();

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	/* Test regular cases
	 */
	msiecftools_getopt_usage_fprint(
	 stream,
	 "msiecfexport",
	 "Use msiecfexport to export items stored in a MSIE Cache File (index.dat).",
	 options,
	 10 );

	msiecftools_getopt_usage_fprint(
	 stream,
	 "msiecfexport",
	 NULL,
	 options,
	 10 );

	/* Test error cases
	 */
	msiecftools_getopt_usage_fprint(
	 NULL,
	 "msiecfexport",
	 "Description",
	 options,
	 10 );

	msiecftools_getopt_usage_fprint(
	 stream,
	 NULL,
	 "Description",
	 options,
	 10 );

	msiecftools_getopt_usage_fprint(
	 stream,
	 "msiecfexport",
	 "Description",
	 NULL,
	 10 );

	fclose(
	 stream );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the msiecftools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_tools_getopt_get_options_string(
     void )
{
	msiecftools_option_t options[ 5 ] = {
		{ 'c', "codepage", "codepage of ASCII strings" },
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output" },
		{ 'x', NULL, NULL },
		{ 0, "source", "the source file" } };
	system_character_t options_string[ 32 ];

	int result = 0;

	/* Test regular cases
	 */
	result = msiecftools_getopt_get_options_string(
	          options,
	          5,
	          options_string,
	          32 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "options_string[ 0 ]",
	 (int) options_string[ 0 ],
	 (int) 'c' );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "options_string[ 1 ]",
	 (int) options_string[ 1 ],
	 (int) ':' );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "options_string[ 2 ]",
	 (int) options_string[ 2 ],
	 (int) 'h' );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "options_string[ 3 ]",
	 (int) options_string[ 3 ],
	 (int) 'v' );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "options_string[ 4 ]",
	 (int) options_string[ 4 ],
	 0 );

	/* Test error cases
	 */
	result = msiecftools_getopt_get_options_string(
	          NULL,
	          5,
	          options_string,
	          32 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = msiecftools_getopt_get_options_string(
	          options,
	          5,
	          NULL,
	          32 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Buffer too small for option character
	 */
	result = msiecftools_getopt_get_options_string(
	          options,
	          5,
	          options_string,
	          0 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Buffer too small for ':'
	 */
	result = msiecftools_getopt_get_options_string(
	          options,
	          5,
	          options_string,
	          1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Buffer too small for terminating NUL
	 */
	result = msiecftools_getopt_get_options_string(
	          options,
	          5,
	          options_string,
	          4 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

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

	MSIECF_TEST_RUN(
	 "msiecftools_getopt_wrapped_fprint",
	 msiecf_test_tools_getopt_wrapped_fprint );

	MSIECF_TEST_RUN(
	 "msiecftools_getopt_usage_fprint",
	 msiecf_test_tools_getopt_usage_fprint );

	MSIECF_TEST_RUN(
	 "msiecftools_getopt_get_options_string",
	 msiecf_test_tools_getopt_get_options_string );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
