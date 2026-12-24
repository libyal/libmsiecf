/*
 * Library io_handle type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "msiecf_test_functions.h"
#include "msiecf_test_libbfio.h"
#include "msiecf_test_libcdata.h"
#include "msiecf_test_libcerror.h"
#include "msiecf_test_libmsiecf.h"
#include "msiecf_test_macros.h"
#include "msiecf_test_memory.h"
#include "msiecf_test_unused.h"

#include "../libmsiecf/libmsiecf_definitions.h"
#include "../libmsiecf/libmsiecf_io_handle.h"
#include "../libmsiecf/libmsiecf_item_descriptor.h"

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

/* Tests the libmsiecf_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	libmsiecf_io_handle_t *io_handle = NULL;
	int result                       = 0;

#if defined( HAVE_MSIECF_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	/* Test regular cases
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

	/* Test error cases
	 */
	result = libmsiecf_io_handle_initialize(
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

	io_handle = (libmsiecf_io_handle_t *) 0x12345678UL;

	result = libmsiecf_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_MSIECF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmsiecf_io_handle_initialize with malloc failing
		 */
		msiecf_test_malloc_attempts_before_fail = test_number;

		result = libmsiecf_io_handle_initialize(
		          &io_handle,
		          &error );

		if( msiecf_test_malloc_attempts_before_fail != -1 )
		{
			msiecf_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libmsiecf_io_handle_free(
				 &io_handle,
				 NULL );
			}
		}
		else
		{
			MSIECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MSIECF_TEST_ASSERT_IS_NULL(
			 "io_handle",
			 io_handle );

			MSIECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libmsiecf_io_handle_initialize with memset failing
		 */
		msiecf_test_memset_attempts_before_fail = test_number;

		result = libmsiecf_io_handle_initialize(
		          &io_handle,
		          &error );

		if( msiecf_test_memset_attempts_before_fail != -1 )
		{
			msiecf_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libmsiecf_io_handle_free(
				 &io_handle,
				 NULL );
			}
		}
		else
		{
			MSIECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MSIECF_TEST_ASSERT_IS_NULL(
			 "io_handle",
			 io_handle );

			MSIECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libmsiecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmsiecf_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libmsiecf_io_handle_free(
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

/* Tests the libmsiecf_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_io_handle_clear(
     void )
{
	libcerror_error_t *error         = NULL;
	libmsiecf_io_handle_t *io_handle = NULL;
	int result                       = 0;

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

	/* Test regular cases
	 */
	result = libmsiecf_io_handle_clear(
	          io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_io_handle_clear(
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

#if defined( HAVE_MSIECF_TEST_MEMORY )

	/* Test libmsiecf_io_handle_clear with memset failing
	 */
	msiecf_test_memset_attempts_before_fail = 0;

	result = libmsiecf_io_handle_clear(
	          io_handle,
	          &error );

	if( msiecf_test_memset_attempts_before_fail != -1 )
	{
		msiecf_test_memset_attempts_before_fail = -1;
	}
	else
	{
		MSIECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MSIECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_MSIECF_TEST_MEMORY ) */

	/* Clean up
	 */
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
	if( io_handle != NULL )
	{
		libmsiecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmsiecf_io_handle_read_hash_table function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_io_handle_read_hash_table(
     void )
{
	uint8_t data[ 512 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcdata_array_t *hash_table     = NULL;
	libcerror_error_t *error         = NULL;
	libmsiecf_io_handle_t *io_handle = NULL;
	int result                       = 0;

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

	result = libcdata_array_initialize(
	          &hash_table,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "hash_table",
	 hash_table );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Build two chained 1-block HASH records at offset 128 and 256
	 */
	if( memory_set(
	     data,
	     0,
	     512 ) == NULL )
	{
		goto on_error;
	}
	/* First HASH record at offset 128 pointing to next offset 256
	 */
	data[ 128 ] = 'H';
	data[ 129 ] = 'A';
	data[ 130 ] = 'S';
	data[ 131 ] = 'H';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 132 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 136 ] ),
	 256 );
	/* Valid, uninitialized, invalid, and unaligned hash entries
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 144 ] ),
	 0x12345600UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 148 ] ),
	 384 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 152 ] ),
	 0x0badf00dUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 156 ] ),
	 384 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 160 ] ),
	 0xdeadbeefUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 164 ] ),
	 384 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 168 ] ),
	 0x12345601UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 172 ] ),
	 384 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 176 ] ),
	 0x12345600UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 180 ] ),
	 129 );

	/* Second HASH record at offset 256 pointing to next offset 0
	 */
	data[ 256 ] = 'H';
	data[ 257 ] = 'A';
	data[ 258 ] = 'S';
	data[ 259 ] = 'H';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 260 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 264 ] ),
	 0 );

	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          512,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libmsiecf_io_handle_read_hash_table(
	          hash_table,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmsiecf_io_handle_read_hash_table(
	          hash_table,
	          io_handle,
	          file_io_handle,
	          128,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmsiecf_io_handle_read_hash_table(
	          hash_table,
	          NULL,
	          file_io_handle,
	          128,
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

	result = libmsiecf_io_handle_read_hash_table(
	          NULL,
	          io_handle,
	          file_io_handle,
	          128,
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

	result = libmsiecf_io_handle_read_hash_table(
	          hash_table,
	          io_handle,
	          NULL,
	          128,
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

	/* Test self-referencing hash table exceeding maximum recursion depth
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 264 ] ),
	 256 );

	result = libmsiecf_io_handle_read_hash_table(
	          hash_table,
	          io_handle,
	          file_io_handle,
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
	result = msiecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_free(
	          &hash_table,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_item_descriptor_free,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "hash_table",
	 hash_table );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( hash_table != NULL )
	{
		libcdata_array_free(
		 &hash_table,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_item_descriptor_free,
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

/* Tests the libmsiecf_io_handle_read_record_scan function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_io_handle_read_record_scan(
     void )
{
	uint8_t data[ 1536 ];

	libbfio_handle_t *file_io_handle               = NULL;
	libcdata_array_t *item_table                   = NULL;
	libcdata_array_t *recovered_item_table         = NULL;
	libcdata_range_list_t *unallocated_block_list  = NULL;
	libcerror_error_t *error                       = NULL;
	libmsiecf_io_handle_t *io_handle               = NULL;
	int number_of_items                            = 0;
	int number_of_recovered_items                  = 0;
	int result                                     = 0;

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

	io_handle->file_size  = 1536;
	io_handle->block_size = 128;

	result = libcdata_array_initialize(
	          &item_table,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &recovered_item_table,
	          0,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_range_list_initialize(
	          &unallocated_block_list,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Mark offsets 768..1280 as unallocated
	 */
	result = libcdata_range_list_insert_range(
	          unallocated_block_list,
	          768,
	          512,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_set(
	     data,
	     0,
	     1536 ) == NULL )
	{
		goto on_error;
	}
	/* Offset 0 (1 block): HASH record
	 */
	data[ 0 ] = 'H';
	data[ 1 ] = 'A';
	data[ 2 ] = 'S';
	data[ 3 ] = 'H';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 4 ] ),
	 1 );

	/* Offset 128 (2 blocks): allocated URL record
	 */
	data[ 128 ] = 'U';
	data[ 129 ] = 'R';
	data[ 130 ] = 'L';
	data[ 131 ] = ' ';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 132 ] ),
	 2 );

	/* Offset 384 (1 block): allocated REDR record
	 */
	data[ 384 ] = 'R';
	data[ 385 ] = 'E';
	data[ 386 ] = 'D';
	data[ 387 ] = 'R';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 388 ] ),
	 1 );

	/* Offset 512 (1 block): allocated LEAK record
	 */
	data[ 512 ] = 'L';
	data[ 513 ] = 'E';
	data[ 514 ] = 'A';
	data[ 515 ] = 'K';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 516 ] ),
	 1 );

	/* Offset 640 (1 block): unknown signature -> marks LEAK record tainted
	 */
	data[ 640 ] = 0x11;

	/* Offset 768 (2 blocks, unallocated): complete recovered URL record
	 */
	data[ 768 ] = 'U';
	data[ 769 ] = 'R';
	data[ 770 ] = 'L';
	data[ 771 ] = ' ';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 772 ] ),
	 2 );

	/* Offset 1024 (2 blocks claimed, unallocated, interrupted at 1152 by REDR):
	 * creates a partial recovered URL item and a recovered REDR item
	 */
	data[ 1024 ] = 'U';
	data[ 1025 ] = 'R';
	data[ 1026 ] = 'L';
	data[ 1027 ] = ' ';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 1028 ] ),
	 2 );

	data[ 1152 ] = 'R';
	data[ 1153 ] = 'E';
	data[ 1154 ] = 'D';
	data[ 1155 ] = 'R';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 1156 ] ),
	 1 );

	/* Offset 1280 (allocated, 0 blocks -> clamped to 1 block)
	 */
	data[ 1280 ] = 'L';
	data[ 1281 ] = 'E';
	data[ 1282 ] = 'A';
	data[ 1283 ] = 'K';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 1284 ] ),
	 0 );

	/* Offset 1408 (allocated, oversized blocks -> clamped to 1 block)
	 */
	data[ 1408 ] = 'R';
	data[ 1409 ] = 'E';
	data[ 1410 ] = 'D';
	data[ 1411 ] = 'R';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 1412 ] ),
	 999 );

	result = msiecf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          1536,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libmsiecf_io_handle_read_record_scan(
	          item_table,
	          recovered_item_table,
	          io_handle,
	          file_io_handle,
	          0,
	          unallocated_block_list,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_get_number_of_entries(
	          item_table,
	          &number_of_items,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_items",
	 number_of_items,
	 5 );

	result = libcdata_array_get_number_of_entries(
	          recovered_item_table,
	          &number_of_recovered_items,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_recovered_items",
	 number_of_recovered_items,
	 3 );

	/* Test error cases
	 */
	result = libmsiecf_io_handle_read_record_scan(
	          NULL,
	          recovered_item_table,
	          io_handle,
	          file_io_handle,
	          0,
	          unallocated_block_list,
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

	result = libmsiecf_io_handle_read_record_scan(
	          item_table,
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          unallocated_block_list,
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

	result = libmsiecf_io_handle_read_record_scan(
	          item_table,
	          recovered_item_table,
	          NULL,
	          file_io_handle,
	          0,
	          unallocated_block_list,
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

	io_handle->block_size = 0;

	result = libmsiecf_io_handle_read_record_scan(
	          item_table,
	          recovered_item_table,
	          io_handle,
	          file_io_handle,
	          0,
	          unallocated_block_list,
	          &error );

	io_handle->block_size = 128;

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmsiecf_io_handle_read_record_scan(
	          item_table,
	          recovered_item_table,
	          io_handle,
	          NULL,
	          0,
	          unallocated_block_list,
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

	result = libmsiecf_io_handle_read_record_scan(
	          item_table,
	          recovered_item_table,
	          io_handle,
	          file_io_handle,
	          -1,
	          unallocated_block_list,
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

	result = libmsiecf_io_handle_read_record_scan(
	          item_table,
	          recovered_item_table,
	          io_handle,
	          file_io_handle,
	          0,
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

	/* Test read past end of file
	 */
	io_handle->file_size = 2048;

	result = libmsiecf_io_handle_read_record_scan(
	          item_table,
	          recovered_item_table,
	          io_handle,
	          file_io_handle,
	          0,
	          unallocated_block_list,
	          &error );

	io_handle->file_size = 1536;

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
	result = msiecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcdata_range_list_free(
	          &unallocated_block_list,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &recovered_item_table,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_item_descriptor_free,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_free(
	          &item_table,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_item_descriptor_free,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libmsiecf_io_handle_free(
	          &io_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( unallocated_block_list != NULL )
	{
		libcdata_range_list_free(
		 &unallocated_block_list,
		 NULL,
		 NULL );
	}
	if( recovered_item_table != NULL )
	{
		libcdata_array_free(
		 &recovered_item_table,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_item_descriptor_free,
		 NULL );
	}
	if( item_table != NULL )
	{
		libcdata_array_free(
		 &item_table,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libmsiecf_item_descriptor_free,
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
	MSIECF_TEST_UNREFERENCED_PARAMETER( argc )
	MSIECF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT )

	MSIECF_TEST_RUN(
	 "libmsiecf_io_handle_initialize",
	 msiecf_test_io_handle_initialize );

	MSIECF_TEST_RUN(
	 "libmsiecf_io_handle_free",
	 msiecf_test_io_handle_free );

	MSIECF_TEST_RUN(
	 "libmsiecf_io_handle_clear",
	 msiecf_test_io_handle_clear );

	MSIECF_TEST_RUN(
	 "libmsiecf_io_handle_read_hash_table",
	 msiecf_test_io_handle_read_hash_table );

	MSIECF_TEST_RUN(
	 "libmsiecf_io_handle_read_record_scan",
	 msiecf_test_io_handle_read_record_scan );

#endif /* defined( __GNUC__ ) && !defined( LIBMSIECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

