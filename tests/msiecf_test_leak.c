/*
 * Library leak type test program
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
#include "../libmsiecf/libmsiecf_leak.h"
#include "../libmsiecf/libmsiecf_leak_values.h"

uint8_t msiecf_test_leak_data1[ 384 ] = {
	0x4c, 0x45, 0x41, 0x4b, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x90, 0x96, 0xc3, 0x14, 0x73, 0x1d, 0xce, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x6c, 0x57, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x60, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x10, 0x90, 0x00, 0x00, 0x00,
	0x41, 0x20, 0x00, 0x00, 0x9c, 0x00, 0x00, 0x00, 0xc6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x6a, 0x42, 0xdc, 0x4c, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6a, 0x42, 0xdc, 0x4c,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x68, 0x74, 0x74, 0x70, 0x3a, 0x2f, 0x2f, 0x73,
	0x75, 0x70, 0x70, 0x6f, 0x72, 0x74, 0x2e, 0x6d, 0x69, 0x63, 0x72, 0x6f, 0x73, 0x6f, 0x66, 0x74,
	0x2e, 0x63, 0x6f, 0x6d, 0x2f, 0x6b, 0x62, 0x2f, 0x32, 0x34, 0x39, 0x37, 0x32, 0x38, 0x31, 0x00,
	0x32, 0x34, 0x39, 0x37, 0x32, 0x38, 0x31, 0x5b, 0x31, 0x5d, 0x00, 0x00, 0x48, 0x54, 0x54, 0x50,
	0x2f, 0x31, 0x2e, 0x31, 0x20, 0x32, 0x30, 0x30, 0x20, 0x4f, 0x4b, 0x0d, 0x0a, 0x43, 0x6f, 0x6e,
	0x74, 0x65, 0x6e, 0x74, 0x2d, 0x54, 0x79, 0x70, 0x65, 0x3a, 0x20, 0x74, 0x65, 0x78, 0x74, 0x2f,
	0x68, 0x74, 0x6d, 0x6c, 0x3b, 0x20, 0x63, 0x68, 0x61, 0x72, 0x73, 0x65, 0x74, 0x3d, 0x75, 0x74,
	0x66, 0x2d, 0x38, 0x0d, 0x0a, 0x43, 0x6f, 0x6e, 0x74, 0x65, 0x6e, 0x74, 0x2d, 0x45, 0x6e, 0x63,
	0x6f, 0x64, 0x69, 0x6e, 0x67, 0x3a, 0x20, 0x67, 0x7a, 0x69, 0x70, 0x0d, 0x0a, 0x58, 0x2d, 0x41,
	0x73, 0x70, 0x4e, 0x65, 0x74, 0x2d, 0x56, 0x65, 0x72, 0x73, 0x69, 0x6f, 0x6e, 0x3a, 0x20, 0x34,
	0x2e, 0x30, 0x2e, 0x33, 0x30, 0x33, 0x31, 0x39, 0x0d, 0x0a, 0x58, 0x2d, 0x50, 0x6f, 0x77, 0x65,
	0x72, 0x65, 0x64, 0x2d, 0x42, 0x79, 0x3a, 0x20, 0x41, 0x53, 0x50, 0x2e, 0x4e, 0x45, 0x54, 0x0d,
	0x0a, 0x58, 0x2d, 0x43, 0x6f, 0x6e, 0x74, 0x65, 0x6e, 0x74, 0x2d, 0x54, 0x79, 0x70, 0x65, 0x2d,
	0x4f, 0x70, 0x74, 0x69, 0x6f, 0x6e, 0x73, 0x3a, 0x20, 0x6e, 0x6f, 0x73, 0x6e, 0x69, 0x66, 0x66,
	0x0d, 0x0a, 0x43, 0x6f, 0x6e, 0x74, 0x65, 0x6e, 0x74, 0x2d, 0x4c, 0x65, 0x6e, 0x67, 0x74, 0x68,
	0x3a, 0x20, 0x32, 0x32, 0x33, 0x38, 0x30, 0x0d, 0x0a, 0x0d, 0x0a, 0x7e, 0x55, 0x3a, 0x2d, 0x0d,
	0x0a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

/* Tests the libmsiecf_leak_get_cached_file_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_leak_get_cached_file_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error                     = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *invalid_item               = NULL;
	uint64_t cached_file_size                    = 0;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libmsiecf_leak_get_cached_file_size(
	          item,
	          &cached_file_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_UINT64(
	 "cached_file_size",
	 cached_file_size,
	 (uint64_t) 22380 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_leak_get_cached_file_size(
	          NULL,
	          &cached_file_size,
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

	result = libmsiecf_leak_get_cached_file_size(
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

	item_descriptor->type        = LIBMSIECF_ITEM_TYPE_URL;
	item_descriptor->flags       = 0;
	item_descriptor->file_offset = 0;
	item_descriptor->record_size = 384;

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

	result = libmsiecf_leak_get_cached_file_size(
	          invalid_item,
	          &cached_file_size,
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
	item_descriptor->type = LIBMSIECF_ITEM_TYPE_LEAK;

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

	result = libmsiecf_leak_get_cached_file_size(
	          invalid_item,
	          &cached_file_size,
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

/* Tests the libmsiecf_leak_get_cache_directory_index function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_leak_get_cache_directory_index(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error      = NULL;
	uint8_t cache_directory_index = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libmsiecf_leak_get_cache_directory_index(
	          item,
	          &cache_directory_index,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_UINT8(
	 "cache_directory_index",
	 cache_directory_index,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_leak_get_cache_directory_index(
	          NULL,
	          &cache_directory_index,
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

	result = libmsiecf_leak_get_cache_directory_index(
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

/* Tests the libmsiecf_leak_get_filename_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_leak_get_filename_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t filename_size     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_leak_get_filename_size(
	          item,
	          &filename_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "filename_size",
	 filename_size,
	 (size_t) 11 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_leak_get_filename_size(
	          NULL,
	          &filename_size,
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

	result = libmsiecf_leak_get_filename_size(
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

/* Tests the libmsiecf_leak_get_filename function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_leak_get_filename(
     libmsiecf_item_t *item )
{
	char filename[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_leak_get_filename(
	          item,
	          filename,
	          64,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = narrow_string_compare(
	          filename,
	          "2497281[1]",
	          11 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_leak_get_filename(
	          NULL,
	          filename,
	          64,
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

	result = libmsiecf_leak_get_filename(
	          item,
	          NULL,
	          64,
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

	result = libmsiecf_leak_get_filename(
	          item,
	          filename,
	          4,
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

/* Tests the libmsiecf_leak_get_utf8_filename_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_leak_get_utf8_filename_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error  = NULL;
	size_t utf8_filename_size = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libmsiecf_leak_get_utf8_filename_size(
	          item,
	          &utf8_filename_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_filename_size",
	 utf8_filename_size,
	 (size_t) 11 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_leak_get_utf8_filename_size(
	          NULL,
	          &utf8_filename_size,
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

	result = libmsiecf_leak_get_utf8_filename_size(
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

/* Tests the libmsiecf_leak_get_utf8_filename function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_leak_get_utf8_filename(
     libmsiecf_item_t *item )
{
	uint8_t utf8_filename[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_leak_get_utf8_filename(
	          item,
	          utf8_filename,
	          64,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf8_filename,
	          "2497281[1]",
	          11 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_leak_get_utf8_filename(
	          NULL,
	          utf8_filename,
	          64,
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

	result = libmsiecf_leak_get_utf8_filename(
	          item,
	          NULL,
	          64,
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

	result = libmsiecf_leak_get_utf8_filename(
	          item,
	          utf8_filename,
	          4,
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

/* Tests the libmsiecf_leak_get_utf16_filename_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_leak_get_utf16_filename_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error   = NULL;
	size_t utf16_filename_size = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libmsiecf_leak_get_utf16_filename_size(
	          item,
	          &utf16_filename_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_filename_size",
	 utf16_filename_size,
	 (size_t) 11 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_leak_get_utf16_filename_size(
	          NULL,
	          &utf16_filename_size,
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

	result = libmsiecf_leak_get_utf16_filename_size(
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

/* Tests the libmsiecf_leak_get_utf16_filename function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_leak_get_utf16_filename(
     libmsiecf_item_t *item )
{
	uint16_t expected_utf16_filename[ 11 ] = {
		0x0032, 0x0034, 0x0039, 0x0037, 0x0032, 0x0038, 0x0031, 0x005b, 0x0031, 0x005d, 0x0000 };

	uint16_t utf16_filename[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_leak_get_utf16_filename(
	          item,
	          utf16_filename,
	          64,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf16_filename,
	          expected_utf16_filename,
	          sizeof( uint16_t ) * 11 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_leak_get_utf16_filename(
	          NULL,
	          utf16_filename,
	          64,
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

	result = libmsiecf_leak_get_utf16_filename(
	          item,
	          NULL,
	          64,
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

	result = libmsiecf_leak_get_utf16_filename(
	          item,
	          utf16_filename,
	          4,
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

/* Tests the filename getters of a leak record without filename
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_leak_no_filename(
     void )
{
	char filename[ 64 ];
	uint8_t record[ 384 ];
	uint8_t utf8_filename[ 64 ];
	uint16_t utf16_filename[ 64 ];

	libcerror_error_t *error                     = NULL;
	libmsiecf_internal_item_t *internal_item     = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *item                       = NULL;
	libmsiecf_leak_values_t *leak_values         = NULL;
	size_t string_size                           = 0;
	int result                                   = 0;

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

	item_descriptor->type        = LIBMSIECF_ITEM_TYPE_LEAK;
	item_descriptor->flags       = 0;
	item_descriptor->file_offset = 0;
	item_descriptor->record_size = 384;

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

	result = libmsiecf_leak_values_initialize(
	          &leak_values,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "leak_values",
	 leak_values );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_copy(
	     record,
	     msiecf_test_leak_data1,
	     384 ) == NULL )
	{
		goto on_error;
	}
	/* Zero the filename offset so the leak record has no filename
	 */
	if( memory_set(
	     &( record[ 60 ] ),
	     0,
	     4 ) == NULL )
	{
		goto on_error;
	}

	result = libmsiecf_leak_values_read_data(
	          leak_values,
	          record,
	          384,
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

	internal_item->value      = (intptr_t *) leak_values;
	internal_item->free_value = (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_leak_values_free;
	leak_values               = NULL;

	/* Test regular cases
	 */
	result = libmsiecf_leak_get_filename_size(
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

	result = libmsiecf_leak_get_filename(
	          item,
	          filename,
	          64,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_leak_get_utf8_filename_size(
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

	result = libmsiecf_leak_get_utf8_filename(
	          item,
	          utf8_filename,
	          64,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_leak_get_utf16_filename_size(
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

	result = libmsiecf_leak_get_utf16_filename(
	          item,
	          utf16_filename,
	          64,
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
	if( leak_values != NULL )
	{
		libmsiecf_leak_values_free(
		 &leak_values,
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
	libcerror_error_t *error                     = NULL;
	libmsiecf_internal_item_t *internal_item     = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *item                       = NULL;
	libmsiecf_leak_values_t *leak_values         = NULL;
	int result                                   = 0;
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

	item_descriptor->type        = LIBMSIECF_ITEM_TYPE_LEAK;
	item_descriptor->flags       = 0;
	item_descriptor->file_offset = 0;
	item_descriptor->record_size = 384;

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

	result = libmsiecf_leak_values_initialize(
	          &leak_values,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "leak_values",
	 leak_values );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_leak_values_read_data(
	          leak_values,
	          msiecf_test_leak_data1,
	          384,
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

	internal_item->value      = (intptr_t *) leak_values;
	internal_item->free_value = (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_leak_values_free;
	leak_values               = NULL;

	/* Run tests
	 */
	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_leak_get_cached_file_size",
	 msiecf_test_leak_get_cached_file_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_leak_get_cache_directory_index",
	 msiecf_test_leak_get_cache_directory_index,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_leak_get_filename_size",
	 msiecf_test_leak_get_filename_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_leak_get_filename",
	 msiecf_test_leak_get_filename,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_leak_get_utf8_filename_size",
	 msiecf_test_leak_get_utf8_filename_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_leak_get_utf8_filename",
	 msiecf_test_leak_get_utf8_filename,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_leak_get_utf16_filename_size",
	 msiecf_test_leak_get_utf16_filename_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_leak_get_utf16_filename",
	 msiecf_test_leak_get_utf16_filename,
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
	 "libmsiecf_leak_no_filename",
	 msiecf_test_leak_no_filename );

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( leak_values != NULL )
	{
		libmsiecf_leak_values_free(
		 &leak_values,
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
