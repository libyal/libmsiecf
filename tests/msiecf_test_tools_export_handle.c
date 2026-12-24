/*
 * Tools export_handle type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "msiecf_test_libcerror.h"
#include "msiecf_test_macros.h"
#include "msiecf_test_memory.h"
#include "msiecf_test_unused.h"

#include "../msiecftools/export_handle.h"
#include "../msiecftools/log_handle.h"

/* Writes a synthetic v5.2 URL record into a 256-byte slot
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_tools_export_handle_write_url_v52(
     uint8_t *slot,
     const char *location,
     const char *filename,
     const char *payload,
     uint32_t expiration_time )
{
	size_t filename_length = 0;
	size_t location_length = 0;
	size_t payload_length  = 0;

	if( ( slot == NULL )
	 || ( location == NULL ) )
	{
		return( -1 );
	}
	slot[ 0 ] = 'U';
	slot[ 1 ] = 'R';
	slot[ 2 ] = 'L';
	slot[ 3 ] = ' ';
	byte_stream_copy_from_uint32_little_endian(
	 &( slot[ 4 ] ),
	 2 );
	/* Secondary and primary FILETIME values
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( slot[ 8 ] ),
	 0x01ce1d788e4487e0ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( slot[ 16 ] ),
	 0x01cdee818e58f980ULL );
	/* Expiration FAT date time (v5.2)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( slot[ 24 ] ),
	 expiration_time );
	/* Cached file size
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( slot[ 32 ] ),
	 1024 );
	/* Location offset = 104
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( slot[ 52 ] ),
	 104 );
	/* Cache directory index = 0
	 */
	slot[ 56 ] = 0;
	/* Last checked FAT date time & number of hits
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( slot[ 80 ] ),
	 0x5244426aUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( slot[ 84 ] ),
	 5 );

	location_length = narrow_string_length(
	                   location );

	if( memory_copy(
	     &( slot[ 104 ] ),
	     location,
	     location_length + 1 ) == NULL )
	{
		return( -1 );
	}
	if( filename != NULL )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( slot[ 60 ] ),
		 180 );

		filename_length = narrow_string_length(
		                   filename );

		if( memory_copy(
		     &( slot[ 180 ] ),
		     filename,
		     filename_length + 1 ) == NULL )
		{
			return( -1 );
		}
	}
	if( payload != NULL )
	{
		payload_length = narrow_string_length(
		                  payload );

		byte_stream_copy_from_uint32_little_endian(
		 &( slot[ 68 ] ),
		 210 );
		byte_stream_copy_from_uint32_little_endian(
		 &( slot[ 72 ] ),
		 (uint32_t) payload_length );

		if( memory_copy(
		     &( slot[ 210 ] ),
		     payload,
		     payload_length ) == NULL )
		{
			return( -1 );
		}
	}
	return( 1 );
}

/* Creates a synthetic v5.2 MSIECF file covering URL types, REDR, LEAK, and recovered items
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_tools_export_handle_create_test_file_v52(
     const char *filename )
{
	const char *url_locations[ 12 ] = {
		"http://example.com/",
		"Cookie:user@example.com/",
		"Visited:user@http://example.com/",
		":2024010120240102: user@http://example.com/",
		":2024010120240108: user@http://example.com/",
		"iedownload:user@http://example.com/",
		"DOMStore:example.com/",
		"feedplat:http://example.com/rss",
		"iecompat:example.com",
		"PrivacIE:example.com",
		"ietld:example.com",
		"userdata:user@example.com" };

	uint8_t data[ 0x6000 ];

	FILE *stream          = NULL;
	size_t write_count    = 0;
	uint32_t expiration   = 0;
	int location_index    = 0;

	if( memory_set(
	     data,
	     0,
	     0x6000 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     data,
	     "Client UrlCache MMF Ver 5.2",
	     28 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 0x6000 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 0x4000 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 36 ] ),
	 64 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 40 ] ),
	 48 );

	/* Cache directory table: 2 directories
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 72 ] ),
	 2 );
	if( memory_copy(
	     &( data[ 80 ] ),
	     "DIR00001",
	     8 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     &( data[ 92 ] ),
	     "DIR00002",
	     8 ) == NULL )
	{
		return( -1 );
	}
	/* Allocation table at 0x250: first 48 blocks (0x4000..0x57ff) allocated,
	 * last 16 blocks (0x5800..0x5fff) unallocated
	 */
	data[ 0x250 ] = 0xff;
	data[ 0x251 ] = 0xff;
	data[ 0x252 ] = 0xff;
	data[ 0x253 ] = 0xff;
	data[ 0x254 ] = 0xff;
	data[ 0x255 ] = 0xff;

	/* HASH record at 0x4000 (1 block)
	 */
	data[ 0x4000 ] = 'H';
	data[ 0x4001 ] = 'A';
	data[ 0x4002 ] = 'S';
	data[ 0x4003 ] = 'H';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4004 ] ),
	 1 );

	/* 12 allocated URL records at 0x4080..0x4c7f (256 bytes each)
	 */
	for( location_index = 0;
	     location_index < 12;
	     location_index++ )
	{
		expiration = ( location_index == 1 ) ? 0xffffffffUL : 0x5244426bUL;

		if( msiecf_test_tools_export_handle_write_url_v52(
		     &( data[ 0x4080 + ( location_index * 256 ) ] ),
		     url_locations[ location_index ],
		     ( location_index == 0 ) ? "index[1].htm" : NULL,
		     ( location_index == 0 ) ? "HTTP/1.1 200 OK" : NULL,
		     expiration ) != 1 )
		{
			return( -1 );
		}
	}
	/* Allocated REDR record at 0x4c80 (1 block)
	 */
	data[ 0x4c80 ] = 'R';
	data[ 0x4c81 ] = 'E';
	data[ 0x4c82 ] = 'D';
	data[ 0x4c83 ] = 'R';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4c84 ] ),
	 1 );
	if( memory_copy(
	     &( data[ 0x4c80 + 16 ] ),
	     "http://redirect.example.com/",
	     29 ) == NULL )
	{
		return( -1 );
	}
	/* Allocated LEAK record at 0x4d00 (2 blocks)
	 */
	data[ 0x4d00 ] = 'L';
	data[ 0x4d01 ] = 'E';
	data[ 0x4d02 ] = 'A';
	data[ 0x4d03 ] = 'K';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4d04 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4d00 + 32 ] ),
	 2048 );
	data[ 0x4d00 + 56 ] = 1;
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4d00 + 60 ] ),
	 144 );
	if( memory_copy(
	     &( data[ 0x4d00 + 144 ] ),
	     "leak[1].bin",
	     12 ) == NULL )
	{
		return( -1 );
	}
	/* Unallocated (recovered) URL record at 0x5800 (2 blocks)
	 */
	if( msiecf_test_tools_export_handle_write_url_v52(
	     &( data[ 0x5800 ] ),
	     "http://recovered.example.com/",
	     "recovered[1].htm",
	     "HTTP/1.1 200 OK",
	     0x5244426bUL ) != 1 )
	{
		return( -1 );
	}
	/* Unallocated (recovered) REDR record at 0x5900 (1 block)
	 */
	data[ 0x5900 ] = 'R';
	data[ 0x5901 ] = 'E';
	data[ 0x5902 ] = 'D';
	data[ 0x5903 ] = 'R';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x5904 ] ),
	 1 );
	if( memory_copy(
	     &( data[ 0x5900 + 16 ] ),
	     "http://recovered-redr.example.com/",
	     35 ) == NULL )
	{
		return( -1 );
	}
	stream = fopen(
	          filename,
	          "wb" );

	if( stream == NULL )
	{
		return( -1 );
	}
	write_count = fwrite(
	               data,
	               1,
	               0x6000,
	               stream );

	fclose(
	 stream );

	if( write_count != 0x6000 )
	{
		remove(
		 filename );

		return( -1 );
	}
	return( 1 );
}

/* Creates a synthetic v4.7 MSIECF file to test v4.7 expiration time formatting
 * Returns 1 if successful or -1 on error
 */
int msiecf_test_tools_export_handle_create_test_file_v47(
     const char *filename )
{
	uint8_t data[ 0x5000 ];

	FILE *stream       = NULL;
	size_t write_count = 0;

	if( memory_set(
	     data,
	     0,
	     0x5000 ) == NULL )
	{
		return( -1 );
	}
	if( memory_copy(
	     data,
	     "Client UrlCache MMF Ver 4.7",
	     28 ) == NULL )
	{
		return( -1 );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 28 ] ),
	 0x5000 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 32 ] ),
	 0x4000 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 36 ] ),
	 32 );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 40 ] ),
	 32 );
	data[ 0x250 ] = 0xff;
	data[ 0x251 ] = 0xff;
	data[ 0x252 ] = 0xff;
	data[ 0x253 ] = 0xff;

	data[ 0x4000 ] = 'H';
	data[ 0x4001 ] = 'A';
	data[ 0x4002 ] = 'S';
	data[ 0x4003 ] = 'H';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4004 ] ),
	 1 );

	/* First v4.7 URL record at 0x4080 with normal FILETIME expiration
	 */
	data[ 0x4080 ] = 'U';
	data[ 0x4081 ] = 'R';
	data[ 0x4082 ] = 'L';
	data[ 0x4083 ] = ' ';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4084 ] ),
	 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 0x4080 + 16 ] ),
	 0x01cdee818e58f980ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 0x4080 + 24 ] ),
	 0x01ce1d788e4487e0ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4080 + 56 ] ),
	 108 );
	if( memory_copy(
	     &( data[ 0x4080 + 108 ] ),
	     "http://v47.example.com/",
	     24 ) == NULL )
	{
		return( -1 );
	}
	/* Second v4.7 URL record at 0x4180 with "Never" (0x7fffffffffffffff) expiration
	 */
	data[ 0x4180 ] = 'U';
	data[ 0x4181 ] = 'R';
	data[ 0x4182 ] = 'L';
	data[ 0x4183 ] = ' ';
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4184 ] ),
	 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 0x4180 + 16 ] ),
	 0x01cdee818e58f980ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( data[ 0x4180 + 24 ] ),
	 0x7fffffffffffffffULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 0x4180 + 56 ] ),
	 108 );
	if( memory_copy(
	     &( data[ 0x4180 + 108 ] ),
	     "http://v47-never.example.com/",
	     30 ) == NULL )
	{
		return( -1 );
	}
	stream = fopen(
	          filename,
	          "wb" );

	if( stream == NULL )
	{
		return( -1 );
	}
	write_count = fwrite(
	               data,
	               1,
	               0x5000,
	               stream );

	fclose(
	 stream );

	if( write_count != 0x5000 )
	{
		remove(
		 filename );

		return( -1 );
	}
	return( 1 );
}

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_MSIECF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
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

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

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
		/* Test export_handle_initialize with malloc failing
		 */
		msiecf_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( msiecf_test_malloc_attempts_before_fail != -1 )
		{
			msiecf_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
		/* Test export_handle_initialize with memset failing
		 */
		msiecf_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( msiecf_test_memset_attempts_before_fail != -1 )
		{
			msiecf_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_tools_export_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_free(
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

/* Tests the export_handle_signal_abort, export_handle_set_export_mode,
 * and export_handle_set_ascii_codepage functions
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_tools_export_handle_options(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort
	 */
	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_signal_abort(
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_export_mode
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "items" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "recovered" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "invalid" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_set_export_mode(
	          NULL,
	          _SYSTEM_STRING( "all" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_mode(
	          export_handle,
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_ascii_codepage
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_free(
	          &export_handle,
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests export_handle_open, export_handle_export_file, and export_handle_close
 * on v5.2 and v4.7 synthetic files
 * Returns 1 if successful or 0 if not
 */
int msiecf_test_tools_export_handle_export_file(
     void )
{
	FILE *stream                   = NULL;
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	log_handle_t *log_handle       = NULL;
	int created_v47                = 0;
	int created_v52                = 0;
	int result                     = 0;

	result = msiecf_test_tools_export_handle_create_test_file_v52(
	          "msiecf_test_tools_export_v52.tmp" );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	created_v52 = 1;

	result = msiecf_test_tools_export_handle_create_test_file_v47(
	          "msiecf_test_tools_export_v47.tmp" );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	created_v47 = 1;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	stream = tmpfile();

	MSIECF_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	export_handle->notify_stream = stream;

	/* Test error cases
	 */
	result = export_handle_open(
	          NULL,
	          _SYSTEM_STRING( "msiecf_test_tools_export_v52.tmp" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "nonexistent_msiecf_export.tmp" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_close(
	          NULL,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_close(
	          export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_file(
	          NULL,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_items(
	          NULL,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_recovered_items(
	          NULL,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_item(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_item(
	          export_handle,
	          NULL,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_item_url(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_item_redirected(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_item_leak(
	          NULL,
	          NULL,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test v5.2 export in EXPORT_MODE_ALL
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "msiecf_test_tools_export_v52.tmp" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MSIECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test EXPORT_MODE_ITEMS and EXPORT_MODE_RECOVERED
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "items" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "recovered" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_close(
	          export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test v4.7 export
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "items" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "msiecf_test_tools_export_v47.tmp" ),
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_close(
	          export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	fclose(
	 stream );

	stream = NULL;

	result = log_handle_free(
	          &log_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	MSIECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "msiecf_test_tools_export_v52.tmp" );
	remove(
	 "msiecf_test_tools_export_v47.tmp" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( created_v52 != 0 )
	{
		remove(
		 "msiecf_test_tools_export_v52.tmp" );
	}
	if( created_v47 != 0 )
	{
		remove(
		 "msiecf_test_tools_export_v47.tmp" );
	}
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
	 "export_handle_initialize",
	 msiecf_test_tools_export_handle_initialize );

	MSIECF_TEST_RUN(
	 "export_handle_free",
	 msiecf_test_tools_export_handle_free );

	MSIECF_TEST_RUN(
	 "export_handle_options",
	 msiecf_test_tools_export_handle_options );

	MSIECF_TEST_RUN(
	 "export_handle_export_file",
	 msiecf_test_tools_export_handle_export_file );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
