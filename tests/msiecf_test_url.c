/*
 * Library url type test program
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

#include "../libmsiecf/libmsiecf_io_handle.h"
#include "../libmsiecf/libmsiecf_item.h"
#include "../libmsiecf/libmsiecf_item_descriptor.h"
#include "../libmsiecf/libmsiecf_url.h"
#include "../libmsiecf/libmsiecf_url_values.h"

uint8_t msiecf_test_url_data1[ 512 ] = {
	0x55, 0x52, 0x4c, 0x20, 0x04, 0x00, 0x00, 0x00, 0x80, 0xf9, 0x58, 0x8e, 0x81, 0xee, 0xcd, 0x01,
	0xe0, 0x87, 0x44, 0x8e, 0x78, 0x1d, 0xce, 0x01, 0x6b, 0x42, 0x44, 0x52, 0x00, 0x00, 0x00, 0x00,
	0x06, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x60, 0x00, 0x00, 0x00, 0x68, 0x00, 0x00, 0x00, 0x02, 0x00, 0x10, 0x10, 0xf8, 0x00, 0x00, 0x00,
	0x41, 0x00, 0x00, 0x00, 0x08, 0x01, 0x00, 0x00, 0xc6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x6a, 0x42, 0x44, 0x52, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6a, 0x42, 0x44, 0x52,
	0x00, 0x00, 0x00, 0x00, 0xef, 0xbe, 0xad, 0xde, 0x68, 0x74, 0x74, 0x70, 0x73, 0x3a, 0x2f, 0x2f,
	0x77, 0x77, 0x77, 0x2e, 0x67, 0x6f, 0x6f, 0x67, 0x6c, 0x65, 0x2e, 0x63, 0x6f, 0x6d, 0x2f, 0x63,
	0x68, 0x61, 0x72, 0x74, 0x3f, 0x63, 0x68, 0x73, 0x3d, 0x31, 0x35, 0x30, 0x78, 0x31, 0x35, 0x30,
	0x26, 0x63, 0x68, 0x74, 0x3d, 0x71, 0x72, 0x26, 0x63, 0x68, 0x6c, 0x3d, 0x68, 0x74, 0x74, 0x70,
	0x3a, 0x2f, 0x2f, 0x6c, 0x69, 0x62, 0x6d, 0x73, 0x69, 0x65, 0x63, 0x66, 0x2e, 0x67, 0x6f, 0x6f,
	0x67, 0x6c, 0x65, 0x63, 0x6f, 0x64, 0x65, 0x2e, 0x63, 0x6f, 0x6d, 0x2f, 0x66, 0x69, 0x6c, 0x65,
	0x73, 0x2f, 0x6c, 0x69, 0x62, 0x6d, 0x73, 0x69, 0x65, 0x63, 0x66, 0x2d, 0x61, 0x6c, 0x70, 0x68,
	0x61, 0x2d, 0x32, 0x30, 0x31, 0x33, 0x30, 0x33, 0x30, 0x35, 0x2e, 0x74, 0x61, 0x72, 0x2e, 0x67,
	0x7a, 0x26, 0x63, 0x68, 0x6c, 0x64, 0x3d, 0x4c, 0x7c, 0x31, 0x26, 0x63, 0x68, 0x6f, 0x65, 0x3d,
	0x55, 0x54, 0x46, 0x2d, 0x38, 0x00, 0xad, 0xde, 0x63, 0x68, 0x61, 0x72, 0x74, 0x5b, 0x31, 0x5d,
	0x2e, 0x70, 0x6e, 0x67, 0x00, 0xbe, 0xad, 0xde, 0x48, 0x54, 0x54, 0x50, 0x2f, 0x31, 0x2e, 0x31,
	0x20, 0x32, 0x30, 0x30, 0x20, 0x4f, 0x4b, 0x0d, 0x0a, 0x58, 0x2d, 0x46, 0x72, 0x61, 0x6d, 0x65,
	0x2d, 0x4f, 0x70, 0x74, 0x69, 0x6f, 0x6e, 0x73, 0x3a, 0x20, 0x41, 0x4c, 0x4c, 0x4f, 0x57, 0x41,
	0x4c, 0x4c, 0x0d, 0x0a, 0x41, 0x63, 0x63, 0x65, 0x73, 0x73, 0x2d, 0x43, 0x6f, 0x6e, 0x74, 0x72,
	0x6f, 0x6c, 0x2d, 0x41, 0x6c, 0x6c, 0x6f, 0x77, 0x2d, 0x4f, 0x72, 0x69, 0x67, 0x69, 0x6e, 0x3a,
	0x20, 0x2a, 0x0d, 0x0a, 0x43, 0x6f, 0x6e, 0x74, 0x65, 0x6e, 0x74, 0x2d, 0x54, 0x79, 0x70, 0x65,
	0x3a, 0x20, 0x69, 0x6d, 0x61, 0x67, 0x65, 0x2f, 0x70, 0x6e, 0x67, 0x0d, 0x0a, 0x58, 0x2d, 0x43,
	0x6f, 0x6e, 0x74, 0x65, 0x6e, 0x74, 0x2d, 0x54, 0x79, 0x70, 0x65, 0x2d, 0x4f, 0x70, 0x74, 0x69,
	0x6f, 0x6e, 0x73, 0x3a, 0x20, 0x6e, 0x6f, 0x73, 0x6e, 0x69, 0x66, 0x66, 0x0d, 0x0a, 0x43, 0x6f,
	0x6e, 0x74, 0x65, 0x6e, 0x74, 0x2d, 0x4c, 0x65, 0x6e, 0x67, 0x74, 0x68, 0x3a, 0x20, 0x31, 0x30,
	0x33, 0x30, 0x0d, 0x0a, 0x58, 0x2d, 0x58, 0x53, 0x53, 0x2d, 0x50, 0x72, 0x6f, 0x74, 0x65, 0x63,
	0x74, 0x69, 0x6f, 0x6e, 0x3a, 0x20, 0x31, 0x3b, 0x20, 0x6d, 0x6f, 0x64, 0x65, 0x3d, 0x62, 0x6c,
	0x6f, 0x63, 0x6b, 0x0d, 0x0a, 0x0d, 0x0a, 0x7e, 0x55, 0x3a, 0x2d, 0x0d, 0x0a, 0x00, 0xad, 0xde,
	0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde,
	0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde,
	0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde, 0xef, 0xbe, 0xad, 0xde };

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

/* Tests the libmsiecf_url_get_type function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_type(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error                     = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *invalid_item               = NULL;
	uint8_t url_item_type                        = 0;
	int result                                   = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_type(
	          item,
	          &url_item_type,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_UINT8(
	 "url_item_type",
	 url_item_type,
	 LIBMSIECF_URL_ITEM_TYPE_CACHE );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_type(
	          NULL,
	          &url_item_type,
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

	result = libmsiecf_url_get_type(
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
	item_descriptor->record_size = 512;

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

	result = libmsiecf_url_get_type(
	          invalid_item,
	          &url_item_type,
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
	item_descriptor->type = LIBMSIECF_ITEM_TYPE_URL;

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

	result = libmsiecf_url_get_type(
	          invalid_item,
	          &url_item_type,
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

/* Tests the libmsiecf_url_get_primary_time function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_primary_time(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	uint64_t primary_time    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_primary_time(
	          item,
	          &primary_time,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_UINT64(
	 "primary_time",
	 primary_time,
	 (uint64_t) 0x01ce1d788e4487e0ULL );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_primary_time(
	          NULL,
	          &primary_time,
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

	result = libmsiecf_url_get_primary_time(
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

/* Tests the libmsiecf_url_get_secondary_time function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_secondary_time(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	uint64_t secondary_time  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_secondary_time(
	          item,
	          &secondary_time,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_UINT64(
	 "secondary_time",
	 secondary_time,
	 (uint64_t) 0x01cdee818e58f980ULL );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_secondary_time(
	          NULL,
	          &secondary_time,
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

	result = libmsiecf_url_get_secondary_time(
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

/* Tests the libmsiecf_url_get_expiration_time function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_expiration_time(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	uint64_t expiration_time = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_expiration_time(
	          item,
	          &expiration_time,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_UINT64(
	 "expiration_time",
	 expiration_time,
	 (uint64_t) 0x5244426b );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_expiration_time(
	          NULL,
	          &expiration_time,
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

	result = libmsiecf_url_get_expiration_time(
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

/* Tests the libmsiecf_url_get_last_checked_time function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_last_checked_time(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	uint32_t fat_date_time   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_last_checked_time(
	          item,
	          &fat_date_time,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_UINT32(
	 "fat_date_time",
	 fat_date_time,
	 (uint32_t) 0x5244426aUL );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_last_checked_time(
	          NULL,
	          &fat_date_time,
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

	result = libmsiecf_url_get_last_checked_time(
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

/* Tests the libmsiecf_url_get_cached_file_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_cached_file_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error  = NULL;
	uint64_t cached_file_size = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_cached_file_size(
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
	 (uint64_t) 1030 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_cached_file_size(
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

	result = libmsiecf_url_get_cached_file_size(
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

/* Tests the libmsiecf_url_get_cache_directory_index function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_cache_directory_index(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error      = NULL;
	uint8_t cache_directory_index = 0;
	int result                    = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_cache_directory_index(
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
	 2 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_cache_directory_index(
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

	result = libmsiecf_url_get_cache_directory_index(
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

/* Tests the libmsiecf_url_get_number_of_hits function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_number_of_hits(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	uint32_t number_of_hits  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_number_of_hits(
	          item,
	          &number_of_hits,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_hits",
	 number_of_hits,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_number_of_hits(
	          NULL,
	          &number_of_hits,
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

	result = libmsiecf_url_get_number_of_hits(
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

/* Tests the libmsiecf_url_get_location_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_location_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_location_size(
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
	 (size_t) 142 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_location_size(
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

	result = libmsiecf_url_get_location_size(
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

/* Tests the libmsiecf_url_get_location function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_location(
     libmsiecf_item_t *item )
{
	char string[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_location(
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
	          "https://www.google.com/chart?chs=150x150&cht=qr&chl=http://libmsiecf.googlecode.com/files/libmsiecf-alpha-20130305.tar.gz&chld=L|1&choe=UTF-8",
	          142 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_url_get_location(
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

	result = libmsiecf_url_get_location(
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

	result = libmsiecf_url_get_location(
	          item,
	          string,
	          32,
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

/* Tests the libmsiecf_url_get_utf8_location_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_utf8_location_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_utf8_location_size(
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
	 (size_t) 142 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_utf8_location_size(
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

	result = libmsiecf_url_get_utf8_location_size(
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

/* Tests the libmsiecf_url_get_utf8_location function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_utf8_location(
     libmsiecf_item_t *item )
{
	uint8_t utf8_string[ 512 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_utf8_location(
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
	          "https://www.google.com/chart?chs=150x150&cht=qr&chl=http://libmsiecf.googlecode.com/files/libmsiecf-alpha-20130305.tar.gz&chld=L|1&choe=UTF-8",
	          142 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_url_get_utf8_location(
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

	result = libmsiecf_url_get_utf8_location(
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

	result = libmsiecf_url_get_utf8_location(
	          item,
	          utf8_string,
	          32,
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

/* Tests the libmsiecf_url_get_utf16_location_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_utf16_location_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_utf16_location_size(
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
	 (size_t) 142 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_utf16_location_size(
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

	result = libmsiecf_url_get_utf16_location_size(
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

/* Tests the libmsiecf_url_get_utf16_location function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_utf16_location(
     libmsiecf_item_t *item )
{
	uint16_t utf16_string[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_utf16_location(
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

	MSIECF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 3 ]",
	 utf16_string[ 3 ],
	 0x0070 );

	MSIECF_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 4 ]",
	 utf16_string[ 4 ],
	 0x0073 );

	/* Test error cases
	 */
	result = libmsiecf_url_get_utf16_location(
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

	result = libmsiecf_url_get_utf16_location(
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

	result = libmsiecf_url_get_utf16_location(
	          item,
	          utf16_string,
	          100,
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

/* Tests the libmsiecf_url_get_filename_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_filename_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_filename_size(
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
	 (size_t) 13 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_filename_size(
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

	result = libmsiecf_url_get_filename_size(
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

/* Tests the libmsiecf_url_get_filename function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_filename(
     libmsiecf_item_t *item )
{
	char filename[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_filename(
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
	          "chart[1].png",
	          13 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_url_get_filename(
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

	result = libmsiecf_url_get_filename(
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

	result = libmsiecf_url_get_filename(
	          item,
	          filename,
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

/* Tests the libmsiecf_url_get_utf8_filename_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_utf8_filename_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_utf8_filename_size(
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
	 (size_t) 13 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_utf8_filename_size(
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

	result = libmsiecf_url_get_utf8_filename_size(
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

/* Tests the libmsiecf_url_get_utf8_filename function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_utf8_filename(
     libmsiecf_item_t *item )
{
	uint8_t utf8_filename[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_utf8_filename(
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
	          "chart[1].png",
	          13 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_url_get_utf8_filename(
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

	result = libmsiecf_url_get_utf8_filename(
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

	result = libmsiecf_url_get_utf8_filename(
	          item,
	          utf8_filename,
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

/* Tests the libmsiecf_url_get_utf16_filename_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_utf16_filename_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_utf16_filename_size(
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
	 (size_t) 13 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_utf16_filename_size(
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

	result = libmsiecf_url_get_utf16_filename_size(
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

/* Tests the libmsiecf_url_get_utf16_filename function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_utf16_filename(
     libmsiecf_item_t *item )
{
	uint16_t expected_utf16_filename[ 13 ] = {
		0x0063, 0x0068, 0x0061, 0x0072, 0x0074, 0x005b, 0x0031, 0x005d, 0x002e, 0x0070, 0x006e, 0x0067, 0x0000 };

	uint16_t utf16_filename[ 64 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_utf16_filename(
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
	          sizeof( uint16_t ) * 13 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_url_get_utf16_filename(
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

	result = libmsiecf_url_get_utf16_filename(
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

	result = libmsiecf_url_get_utf16_filename(
	          item,
	          utf16_filename,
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

/* Tests the libmsiecf_url_get_data_size function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_data_size(
     libmsiecf_item_t *item )
{
	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_data_size(
	          item,
	          &data_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 198 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_url_get_data_size(
	          NULL,
	          &data_size,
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

	result = libmsiecf_url_get_data_size(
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

/* Tests the libmsiecf_url_get_data function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_get_data(
     libmsiecf_item_t *item )
{
	uint8_t data[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_data(
	          item,
	          data,
	          256,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          data,
	          "HTTP/1.1 200 OK\r\nX-Frame-Options: A",
	          32 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libmsiecf_url_get_data(
	          NULL,
	          data,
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

	result = libmsiecf_url_get_data(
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

	result = libmsiecf_url_get_data(
	          item,
	          data,
	          32,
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

/* Tests the location getters of a URL record without location
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_no_location(
     void )
{
	char string[ 512 ];
	uint8_t record[ 512 ];
	uint8_t utf8_string[ 512 ];
	uint16_t utf16_string[ 256 ];

	libcerror_error_t *error                     = NULL;
	libmsiecf_internal_item_t *internal_item     = NULL;
	libmsiecf_io_handle_t *io_handle             = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *item                       = NULL;
	libmsiecf_url_values_t *url_values           = NULL;
	size_t string_size                           = 0;
	int result                                   = 0;

	/* Initialize test
	 */
	if( memory_copy(
	     record,
	     msiecf_test_url_data1,
	     512 ) == NULL )
	{
		goto on_error;
	}
	/* Zero the location offset so the URL record has no location
	 */
	if( memory_set(
	     &( record[ 52 ] ),
	     0,
	     4 ) == NULL )
	{
		goto on_error;
	}

	result = libmsiecf_io_handle_initialize(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->ascii_codepage = LIBMSIECF_CODEPAGE_WINDOWS_1252;
	io_handle->major_version  = 5;
	io_handle->minor_version  = 2;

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
	item_descriptor->record_size = 512;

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

	result = libmsiecf_url_values_initialize(
	          &url_values,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "url_values",
	 url_values );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_url_values_read_data(
	          url_values,
	          io_handle,
	          record,
	          512,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_item->value      = (intptr_t *) url_values;
	internal_item->free_value = (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_url_values_free;
	url_values                = NULL;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_location_size(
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

	result = libmsiecf_url_get_location(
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

	result = libmsiecf_url_get_utf8_location_size(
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

	result = libmsiecf_url_get_utf8_location(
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

	result = libmsiecf_url_get_utf16_location_size(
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

	result = libmsiecf_url_get_utf16_location(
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

	result = libmsiecf_io_handle_free(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( url_values != NULL )
	{
		libmsiecf_url_values_free(
		 &url_values,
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
	if( io_handle != NULL )
	{
		libmsiecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the filename getters of a URL record without filename
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_no_filename(
     void )
{
	char filename[ 64 ];
	uint8_t record[ 512 ];
	uint8_t utf8_filename[ 64 ];
	uint16_t utf16_filename[ 64 ];

	libcerror_error_t *error                     = NULL;
	libmsiecf_internal_item_t *internal_item     = NULL;
	libmsiecf_io_handle_t *io_handle             = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *item                       = NULL;
	libmsiecf_url_values_t *url_values           = NULL;
	size_t string_size                           = 0;
	int result                                   = 0;

	/* Initialize test
	 */
	if( memory_copy(
	     record,
	     msiecf_test_url_data1,
	     512 ) == NULL )
	{
		goto on_error;
	}
	/* Zero the filename offset so the URL record has no filename
	 */
	if( memory_set(
	     &( record[ 60 ] ),
	     0,
	     4 ) == NULL )
	{
		goto on_error;
	}

	result = libmsiecf_io_handle_initialize(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->ascii_codepage = LIBMSIECF_CODEPAGE_WINDOWS_1252;
	io_handle->major_version  = 5;
	io_handle->minor_version  = 2;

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
	item_descriptor->record_size = 512;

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

	result = libmsiecf_url_values_initialize(
	          &url_values,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "url_values",
	 url_values );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_url_values_read_data(
	          url_values,
	          io_handle,
	          record,
	          512,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_item->value      = (intptr_t *) url_values;
	internal_item->free_value = (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_url_values_free;
	url_values                = NULL;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_filename_size(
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

	result = libmsiecf_url_get_filename(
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

	result = libmsiecf_url_get_utf8_filename_size(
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

	result = libmsiecf_url_get_utf8_filename(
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

	result = libmsiecf_url_get_utf16_filename_size(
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

	result = libmsiecf_url_get_utf16_filename(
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

	result = libmsiecf_io_handle_free(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( url_values != NULL )
	{
		libmsiecf_url_values_free(
		 &url_values,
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
	if( io_handle != NULL )
	{
		libmsiecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the data getters of a URL record without data
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_no_data(
     void )
{
	uint8_t data[ 256 ];
	uint8_t record[ 512 ];

	libcerror_error_t *error                     = NULL;
	libmsiecf_internal_item_t *internal_item     = NULL;
	libmsiecf_io_handle_t *io_handle             = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *item                       = NULL;
	libmsiecf_url_values_t *url_values           = NULL;
	size_t data_size                             = 0;
	int result                                   = 0;

	/* Initialize test
	 */
	if( memory_copy(
	     record,
	     msiecf_test_url_data1,
	     512 ) == NULL )
	{
		goto on_error;
	}
	/* Zero the data offset and size so the URL record has no data
	 */
	if( memory_set(
	     &( record[ 68 ] ),
	     0,
	     8 ) == NULL )
	{
		goto on_error;
	}

	result = libmsiecf_io_handle_initialize(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->ascii_codepage = LIBMSIECF_CODEPAGE_WINDOWS_1252;
	io_handle->major_version  = 5;
	io_handle->minor_version  = 2;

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
	item_descriptor->record_size = 512;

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

	result = libmsiecf_url_values_initialize(
	          &url_values,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "url_values",
	 url_values );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_url_values_read_data(
	          url_values,
	          io_handle,
	          record,
	          512,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_item->value      = (intptr_t *) url_values;
	internal_item->free_value = (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_url_values_free;
	url_values                = NULL;

	/* Test regular cases
	 */
	result = libmsiecf_url_get_data_size(
	          item,
	          &data_size,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_url_get_data(
	          item,
	          data,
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

	result = libmsiecf_io_handle_free(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( url_values != NULL )
	{
		libmsiecf_url_values_free(
		 &url_values,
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
	if( io_handle != NULL )
	{
		libmsiecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the URL item type detection from the location prefix
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_url_type_detection(
     void )
{
	const char *locations[ 17 ] = {
		"iedownload: http://example.com/setup.exe",
		"DOMStore: URL|http://example.com|data",
		"feedplat: RSS|http://example.com/rss.xml",
		"iecompat: http://example.com/site",
		"PrivacIE: http://example.com|filter",
		"userdata: http://example.com/data",
		"Visited: user@http://example.com/page",
		"Cookie: http://example.com",
		"ietld: http://example.com",
		":2013010120130102:",
		":2013010120130108:",
		":2013010120130103:",
		":2013033120130401:",
		":2012022920120301:",
		":2013043020130501:",
		":2013022820130301:",
		":2013123120140101:" };

	uint8_t expected_url_item_types[ 17 ] = {
		LIBMSIECF_URL_ITEM_TYPE_DOWNLOAD,
		LIBMSIECF_URL_ITEM_TYPE_DOM_STORE,
		LIBMSIECF_URL_ITEM_TYPE_RSS_FEED,
		LIBMSIECF_URL_ITEM_TYPE_COMPATIBILITY,
		LIBMSIECF_URL_ITEM_TYPE_INPRIVATE_FILTERING,
		LIBMSIECF_URL_ITEM_TYPE_USER_DATA,
		LIBMSIECF_URL_ITEM_TYPE_HISTORY,
		LIBMSIECF_URL_ITEM_TYPE_COOKIE,
		LIBMSIECF_URL_ITEM_TYPE_TLD,
		LIBMSIECF_URL_ITEM_TYPE_HISTORY_DAILY,
		LIBMSIECF_URL_ITEM_TYPE_HISTORY_WEEKLY,
		LIBMSIECF_URL_ITEM_TYPE_CACHE,
		LIBMSIECF_URL_ITEM_TYPE_HISTORY_DAILY,
		LIBMSIECF_URL_ITEM_TYPE_HISTORY_DAILY,
		LIBMSIECF_URL_ITEM_TYPE_HISTORY_DAILY,
		LIBMSIECF_URL_ITEM_TYPE_HISTORY_DAILY,
		LIBMSIECF_URL_ITEM_TYPE_HISTORY_DAILY };

	uint8_t record[ 512 ];

	libcerror_error_t *error                     = NULL;
	libmsiecf_internal_item_t *internal_item     = NULL;
	libmsiecf_io_handle_t *io_handle             = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *item                       = NULL;
	libmsiecf_url_values_t *url_values           = NULL;
	size_t location_length                       = 0;
	uint8_t url_item_type                        = 0;
	int location_index                           = 0;
	int result                                   = 0;

	/* Initialize test
	 */
	result = libmsiecf_io_handle_initialize(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->ascii_codepage = LIBMSIECF_CODEPAGE_WINDOWS_1252;
	io_handle->major_version  = 5;
	io_handle->minor_version  = 2;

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
	item_descriptor->record_size = 512;

	/* Test regular cases
	 */
	for( location_index = 0;
	     location_index < 17;
	     location_index++ )
	{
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

		result = libmsiecf_url_values_initialize(
		          &url_values,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "url_values",
		 url_values );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( memory_copy(
		     record,
		     msiecf_test_url_data1,
		     512 ) == NULL )
		{
			goto on_error;
		}
		/* Replace the location with the prefixed variant
		 */
		if( memory_set(
		     &( record[ 104 ] ),
		     0,
		     142 ) == NULL )
		{
			goto on_error;
		}

		location_length = narrow_string_length(
		                   locations[ location_index ] );

		narrow_string_copy(
		 (char *) &( record[ 104 ] ),
		 locations[ location_index ],
		 location_length );

		result = libmsiecf_url_values_read_data(
		          url_values,
		          io_handle,
		          record,
		          512,
		          0,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		internal_item->value      = (intptr_t *) url_values;
		internal_item->free_value = (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_url_values_free;
		url_values                = NULL;

		result = libmsiecf_url_get_type(
		          item,
		          &url_item_type,
		          &error );

		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MSIECF_TEST_ASSERT_EQUAL_UINT8(
		 "url_item_type",
		 url_item_type,
		 expected_url_item_types[ location_index ] );

		MSIECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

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
	}
	/* Clean up
	 */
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

	result = libmsiecf_io_handle_free(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( url_values != NULL )
	{
		libmsiecf_url_values_free(
		 &url_values,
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
	if( io_handle != NULL )
	{
		libmsiecf_io_handle_free(
		 &io_handle,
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
	libmsiecf_io_handle_t *io_handle             = NULL;
	libmsiecf_item_descriptor_t *item_descriptor = NULL;
	libmsiecf_item_t *item                       = NULL;
	libmsiecf_url_values_t *url_values           = NULL;
	int result                                   = 0;
#endif

	MSIECF_TEST_UNREFERENCED_PARAMETER( argc )
	MSIECF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize item for tests
	 */
	result = libmsiecf_io_handle_initialize(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->ascii_codepage = LIBMSIECF_CODEPAGE_WINDOWS_1252;
	io_handle->major_version  = 5;
	io_handle->minor_version  = 2;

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
	item_descriptor->record_size = 512;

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

	result = libmsiecf_url_values_initialize(
	          &url_values,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "url_values",
	 url_values );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_url_values_read_data(
	          url_values,
	          io_handle,
	          msiecf_test_url_data1,
	          512,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal_item->value      = (intptr_t *) url_values;
	internal_item->free_value = (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_url_values_free;
	url_values                = NULL;

	/* Run tests
	 */
	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_type",
	 msiecf_test_url_get_type,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_primary_time",
	 msiecf_test_url_get_primary_time,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_secondary_time",
	 msiecf_test_url_get_secondary_time,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_expiration_time",
	 msiecf_test_url_get_expiration_time,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_last_checked_time",
	 msiecf_test_url_get_last_checked_time,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_cached_file_size",
	 msiecf_test_url_get_cached_file_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_cache_directory_index",
	 msiecf_test_url_get_cache_directory_index,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_number_of_hits",
	 msiecf_test_url_get_number_of_hits,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_location_size",
	 msiecf_test_url_get_location_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_location",
	 msiecf_test_url_get_location,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_utf8_location_size",
	 msiecf_test_url_get_utf8_location_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_utf8_location",
	 msiecf_test_url_get_utf8_location,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_utf16_location_size",
	 msiecf_test_url_get_utf16_location_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_utf16_location",
	 msiecf_test_url_get_utf16_location,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_filename_size",
	 msiecf_test_url_get_filename_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_filename",
	 msiecf_test_url_get_filename,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_utf8_filename_size",
	 msiecf_test_url_get_utf8_filename_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_utf8_filename",
	 msiecf_test_url_get_utf8_filename,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_utf16_filename_size",
	 msiecf_test_url_get_utf16_filename_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_utf16_filename",
	 msiecf_test_url_get_utf16_filename,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_data_size",
	 msiecf_test_url_get_data_size,
	 item );

	MSIECF_TEST_RUN_WITH_ARGS(
	 "libmsiecf_url_get_data",
	 msiecf_test_url_get_data,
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

	result = libmsiecf_io_handle_free(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	MSIECF_TEST_RUN(
	 "libmsiecf_url_no_location",
	 msiecf_test_url_no_location );

	MSIECF_TEST_RUN(
	 "libmsiecf_url_no_filename",
	 msiecf_test_url_no_filename );

	MSIECF_TEST_RUN(
	 "libmsiecf_url_no_data",
	 msiecf_test_url_no_data );

	MSIECF_TEST_RUN(
	 "libmsiecf_url_type_detection",
	 msiecf_test_url_type_detection );

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( url_values != NULL )
	{
		libmsiecf_url_values_free(
		 &url_values,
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
	if( io_handle != NULL )
	{
		libmsiecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */
}
