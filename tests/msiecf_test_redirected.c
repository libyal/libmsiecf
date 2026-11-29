/*
 * Library redirected type test program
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
#include <memory.h>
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

#include "../libmsiecf/libmsiecf_item.h"
#include "../libmsiecf/libmsiecf_item_descriptor.h"
#include "../libmsiecf/libmsiecf_redirected.h"
#include "../libmsiecf/libmsiecf_redirected_values.h"

uint8_t msiecf_test_redirected_data1[ 128 ] = {
	0x52, 0x45, 0x44, 0x52, 0x01, 0x00, 0x00, 0x00, 0xc8, 0x53, 0x00, 0x00, 0x40, 0x8e, 0xf0, 0xae,
	0x68, 0x74, 0x74, 0x70, 0x3a, 0x2f, 0x2f, 0x67, 0x6f, 0x2e, 0x6d, 0x69, 0x63, 0x72, 0x6f, 0x73,
	0x6f, 0x66, 0x74, 0x2e, 0x63, 0x6f, 0x6d, 0x2f, 0x66, 0x77, 0x6c, 0x69, 0x6e, 0x6b, 0x2f, 0x3f,
	0x6c, 0x69, 0x6e, 0x6b, 0x69, 0x64, 0x3d, 0x32, 0x30, 0x39, 0x31, 0x39, 0x31, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

/* Tests the libmsiecf_redirected_get_location_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_redirected_get_location_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error                     = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *invalid_item               = NULL;
	size_t string_size                           = 0;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libmsiecf_redirected_get_location_size(
	          item,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 46 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_redirected_get_location_size(
	          NULL,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_redirected_get_location_size(
	          item,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test unsupported item type
	 */
	result = libmsiecf_item_descriptor_initialize(
	          &item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "item_descriptor",
	 item_descriptor );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	item_descriptor->type        = LIBMSIECF_ITEM_TYPE_LEAK;
	item_descriptor->flags       = 0;
	item_descriptor->file_offset = 0;
	item_descriptor->record_size = 128;

	result = libmsiecf_item_initialize(
	          &invalid_item,
	          item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "invalid_item",
	 invalid_item );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_redirected_get_location_size(
	          invalid_item,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_item_free(
	          &invalid_item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "invalid_item",
	 invalid_item );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test item without values
	 */
	item_descriptor->type = LIBMSIECF_ITEM_TYPE_REDIRECTED;

	result = libmsiecf_item_initialize(
	          &invalid_item,
	          item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "invalid_item",
	 invalid_item );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_redirected_get_location_size(
	          invalid_item,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libmsiecf_item_free(
	          &invalid_item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "invalid_item",
	 invalid_item );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_item_descriptor_free(
	          &item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "item_descriptor",
	 item_descriptor );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( invalid_item != NULL )
	{
		libmsiecf_item_free(
		 &invalid_item,
		 NULL );
	}
	if( item_descriptor != NULL )
	{
		libmsiecf_item_descriptor_free(
		 &item_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmsiecf_redirected_get_location function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_redirected_get_location(
     libmsiecf_item_t *item )
{
	char string[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_redirected_get_location(
	          item,
	          string,
	          512,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          string,
	          "http://go.microsoft.com/fwlink/?linkid=209191",
	          46 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_redirected_get_location(
	          NULL,
	          string,
	          512,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_redirected_get_location(
	          item,
	          NULL,
	          512,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_redirected_get_location(
	          item,
	          string,
	          8,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libmsiecf_redirected_get_utf8_location_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_redirected_get_utf8_location_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_redirected_get_utf8_location_size(
	          item,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 46 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_redirected_get_utf8_location_size(
	          NULL,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_redirected_get_utf8_location_size(
	          item,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libmsiecf_redirected_get_utf8_location function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_redirected_get_utf8_location(
     libmsiecf_item_t *item )
{
	uint8_t utf8_string[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_redirected_get_utf8_location(
	          item,
	          utf8_string,
	          512,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_string,
	          "http://go.microsoft.com/fwlink/?linkid=209191",
	          46 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_redirected_get_utf8_location(
	          NULL,
	          utf8_string,
	          512,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_redirected_get_utf8_location(
	          item,
	          NULL,
	          512,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_redirected_get_utf8_location(
	          item,
	          utf8_string,
	          8,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libmsiecf_redirected_get_utf16_location_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_redirected_get_utf16_location_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_redirected_get_utf16_location_size(
	          item,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 46 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_redirected_get_utf16_location_size(
	          NULL,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_redirected_get_utf16_location_size(
	          item,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libmsiecf_redirected_get_utf16_location function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_redirected_get_utf16_location(
     libmsiecf_item_t *item )
{
	uint16_t utf16_string[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_redirected_get_utf16_location(
	          item,
	          utf16_string,
	          256,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MSIECF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 0x0068 );

	MSIECF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 1 ]",
	 utf16_string[ 1 ],
	 0x0074 );

	MSIECF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 2 ]",
	 utf16_string[ 2 ],
	 0x0074 );

	/* Test error cases
	 */
	result = libmsiecf_redirected_get_utf16_location(
	          NULL,
	          utf16_string,
	          256,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_redirected_get_utf16_location(
	          item,
	          NULL,
	          256,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_redirected_get_utf16_location(
	          item,
	          utf16_string,
	          8,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the location getters of a redirected record without location
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_redirected_no_location(
     void )
{
	char string[ 512 ];
	uint8_t utf8_string[ 512 ];
	uint16_t utf16_string[ 256 ];

	libcerror_error_t *error                         = NULL;
	libmsiecf_internal_item_t *internal_item         = NULL;
	libmsiecf_item_descriptor_t *item_descriptor     = NULL;
	libmsiecf_item_t *item                           = NULL;
	libmsiecf_redirected_values_t *redirected_values = NULL;
	size_t string_size                               = 0;
	int result                                       = 0;

	/* Initialize test
	 */
	result = libmsiecf_item_descriptor_initialize(
	          &item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "item_descriptor",
	 item_descriptor );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	item_descriptor->type        = LIBMSIECF_ITEM_TYPE_REDIRECTED;
	item_descriptor->flags       = 0;
	item_descriptor->file_offset = 0;
	item_descriptor->record_size = 128;

	result = libmsiecf_item_initialize(
	          &item,
	          item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "item",
	 item );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_item = (libmsiecf_internal_item_t *) item;

	result = libmsiecf_redirected_values_initialize(
	          &redirected_values,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "redirected_values",
	 redirected_values );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_item->value      = (intptr_t *) redirected_values;
	internal_item->free_value = (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_redirected_values_free;
	redirected_values         = NULL;

	/* Test regular cases
	 */
	result = libmsiecf_redirected_get_location_size(
	          item,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_redirected_get_location(
	          item,
	          string,
	          512,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_redirected_get_utf8_location_size(
	          item,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_redirected_get_utf8_location(
	          item,
	          utf8_string,
	          512,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_redirected_get_utf16_location_size(
	          item,
	          &string_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_redirected_get_utf16_location(
	          item,
	          utf16_string,
	          256,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libmsiecf_item_free(
	          &item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "item",
	 item );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_item_descriptor_free(
	          &item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "item_descriptor",
	 item_descriptor );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( redirected_values != NULL )
	{
		libmsiecf_redirected_values_free(
		 &redirected_values,
		 NULL );
	}
	if( item != NULL )
	{
		libmsiecf_item_free(
		 &item,
		 NULL );
	}
	if( item_descriptor != NULL )
	{
		libmsiecf_item_descriptor_free(
		 &item_descriptor,
		 NULL );
	}
	return( 0 );
}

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
#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )
	libcerror_error_t *error                         = NULL;
	libmsiecf_internal_item_t *internal_item         = NULL;
	libmsiecf_item_descriptor_t *item_descriptor     = NULL;
	libmsiecf_item_t *item                           = NULL;
	libmsiecf_redirected_values_t *redirected_values = NULL;
	int result                                       = 0;
#endif

	MSIECF_TEST_UNREFERENCED_PARAMETER( argc )
	MSIECF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize item for tests
	 */
	result = libmsiecf_item_descriptor_initialize(
	          &item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "item_descriptor",
	 item_descriptor );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	item_descriptor->type        = LIBMSIECF_ITEM_TYPE_REDIRECTED;
	item_descriptor->flags       = 0;
	item_descriptor->file_offset = 0;
	item_descriptor->record_size = 128;

	result = libmsiecf_item_initialize(
	          &item,
	          item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "item",
	 item );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_item = (libmsiecf_internal_item_t *) item;

	result = libmsiecf_redirected_values_initialize(
	          &redirected_values,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "redirected_values",
	 redirected_values );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_redirected_values_read_data(
	          redirected_values,
	          msiecf_test_redirected_data1,
	          128,
	          LIBMSIECF_CODEPAGE_WINDOWS_1252,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_item->value      = (intptr_t *) redirected_values;
	internal_item->free_value = (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_redirected_values_free;
	redirected_values         = NULL;

	/* Run tests
	 */
	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_redirected_get_location_size",
	 msiecf_test_redirected_get_location_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_redirected_get_location",
	 msiecf_test_redirected_get_location,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_redirected_get_utf8_location_size",
	 msiecf_test_redirected_get_utf8_location_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_redirected_get_utf8_location",
	 msiecf_test_redirected_get_utf8_location,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_redirected_get_utf16_location_size",
	 msiecf_test_redirected_get_utf16_location_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_redirected_get_utf16_location",
	 msiecf_test_redirected_get_utf16_location,
	 item );

	/* Clean up
	 */
	result = libmsiecf_item_free(
	          &item,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "item",
	 item );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_item_descriptor_free(
	          &item_descriptor,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "item_descriptor",
	 item_descriptor );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	MSIECF_TEST_RUN(
	 "libmsiecf_redirected_no_location",
	 msiecf_test_redirected_no_location );

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( redirected_values != NULL )
	{
		libmsiecf_redirected_values_free(
		 &redirected_values,
		 NULL );
	}
	if( item != NULL )
	{
		libmsiecf_item_free(
		 &item,
		 NULL );
	}
	if( item_descriptor != NULL )
	{
		libmsiecf_item_descriptor_free(
		 &item_descriptor,
		 NULL );
	}
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */
}
