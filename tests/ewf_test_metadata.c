/*
 * Library metadata functions test program
 *
 * Copyright (C) 2006-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_macros.h"
#include "ewf_test_unused.h"

#include "../libewf/libewf_handle.h"
#include "../libewf/libewf_metadata.h"
#include "../libewf/libewf_read_io_handle.h"

#if defined( HAVE_WRITE_SUPPORT )

/* Opens a write handle for testing metadata functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_metadata_open_write_handle(
     libewf_handle_t **handle,
     libcerror_error_t **error )
{
	char *filenames[ 1 ] = { "ewf_test_metadata_tmp" };

	int result = 0;

	result = libewf_handle_initialize(
	          handle,
	          error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 *handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 *error );

	result = libewf_handle_open(
	          *handle,
	          filenames,
	          1,
	          LIBEWF_OPEN_WRITE,
	          error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 *error );

	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libewf_handle_free(
		 handle,
		 NULL );
	}
	return( 0 );
}

/* Closes and frees a write handle
 * Returns 1 if successful or 0 if not
 */
int ewf_test_metadata_close_handle(
     libewf_handle_t **handle,
     libcerror_error_t **error )
{
	int result = 0;

	if( *handle != NULL )
	{
		result = libewf_handle_close(
		          *handle,
		          error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 *error );

		result = libewf_handle_free(
		          handle,
		          error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "handle",
		 *handle );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 *error );
	}
	remove(
	 "ewf_test_metadata_tmp.E01" );
	remove(
	 "ewf_test_metadata_tmp.e01" );

	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libewf_handle_free(
		 handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the media geometry getters and setters
 * Returns 1 if successful or 0 if not
 */
int ewf_test_metadata_media_geometry(
     void )
{
	libcerror_error_t *error   = NULL;
	libewf_handle_t *handle    = NULL;
	size32_t chunk_size        = 0;
	size64_t media_size        = 0;
	uint64_t number_of_sectors = 0;
	uint32_t bytes_per_sector  = 0;
	uint32_t error_granularity = 0;
	uint32_t number_of_chunks  = 0;
	uint32_t sectors_per_chunk = 0;
	int result                 = 0;

	result = ewf_test_metadata_open_write_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test sectors_per_chunk
	 */
	result = libewf_handle_set_sectors_per_chunk(
	          handle,
	          128,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_sectors_per_chunk(
	          handle,
	          &sectors_per_chunk,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "sectors_per_chunk",
	 sectors_per_chunk,
	 (uint32_t) 128 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases for sectors_per_chunk
	 */
	result = libewf_handle_set_sectors_per_chunk(
	          NULL,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_sectors_per_chunk(
	          handle,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_sectors_per_chunk(
	          NULL,
	          &sectors_per_chunk,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_sectors_per_chunk(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test bytes_per_sector
	 */
	result = libewf_handle_set_bytes_per_sector(
	          handle,
	          512,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_bytes_per_sector(
	          handle,
	          &bytes_per_sector,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "bytes_per_sector",
	 bytes_per_sector,
	 (uint32_t) 512 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_set_bytes_per_sector(
	          NULL,
	          512,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_bytes_per_sector(
	          handle,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_bytes_per_sector(
	          NULL,
	          &bytes_per_sector,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_bytes_per_sector(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test media_size and derived number_of_sectors and chunk_size
	 */
	result = libewf_handle_set_media_size(
	          handle,
	          (size64_t) 1048576,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 (uint64_t) media_size,
	 (uint64_t) 1048576 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_set_media_size(
	          NULL,
	          1024,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_media_size(
	          NULL,
	          &media_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_media_size(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_sectors(
	          handle,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "number_of_sectors",
	 number_of_sectors,
	 (uint64_t) 2048 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_number_of_sectors(
	          NULL,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_sectors(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_chunk_size(
	          handle,
	          &chunk_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "chunk_size",
	 (uint32_t) chunk_size,
	 (uint32_t) 65536 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_chunk_size(
	          NULL,
	          &chunk_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_chunk_size(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error_granularity
	 */
	result = libewf_handle_set_error_granularity(
	          handle,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_error_granularity(
	          handle,
	          &error_granularity,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "error_granularity",
	 error_granularity,
	 (uint32_t) 64 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_set_error_granularity(
	          NULL,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_error_granularity(
	          NULL,
	          &error_granularity,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_error_granularity(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test number_of_chunks_written and set_read_zero_chunk_on_error
	 */
	result = libewf_handle_get_number_of_chunks_written(
	          handle,
	          &number_of_chunks,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_chunks",
	 number_of_chunks,
	 (uint32_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_number_of_chunks_written(
	          NULL,
	          &number_of_chunks,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_chunks_written(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_read_zero_chunk_on_error(
	          handle,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_read_zero_chunk_on_error(
	          NULL,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = ewf_test_metadata_close_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests compression, media type, media flags, format, GUID, hashes, and copy_media_values
 * Returns 1 if successful or 0 if not
 */
int ewf_test_metadata_media_attributes(
     void )
{
	uint8_t guid_in[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };
	uint8_t guid_out[ 16 ];
	uint8_t md5_in[ 16 ] = {
		0xd4, 0x1d, 0x8c, 0xd9, 0x8f, 0x00, 0xb2, 0x04,
		0xe9, 0x80, 0x09, 0x98, 0xec, 0xf8, 0x42, 0x7e };
	uint8_t md5_out[ 16 ];
	uint8_t sha1_in[ 20 ] = {
		0xda, 0x39, 0xa3, 0xee, 0x5e, 0x6b, 0x4b, 0x0d,
		0x32, 0x55, 0xbf, 0xef, 0x95, 0x60, 0x18, 0x90,
		0xaf, 0xd8, 0x07, 0x09 };
	uint8_t sha1_out[ 20 ];

	libcerror_error_t *error           = NULL;
	libewf_handle_t *destination       = NULL;
	libewf_handle_t *handle            = NULL;
	size32_t chunk_size                = 0;
	int8_t compression_level           = 0;
	uint8_t compression_flags          = 0;
	uint8_t format                     = 0;
	uint8_t media_flags                = 0;
	uint8_t media_type                 = 0;
	int result                         = 0;

	result = ewf_test_metadata_open_write_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test compression values
	 */
	result = libewf_handle_set_compression_values(
	          handle,
	          LIBEWF_COMPRESSION_BEST,
	          LIBEWF_COMPRESS_FLAG_USE_EMPTY_BLOCK_COMPRESSION,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_compression_values(
	          handle,
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT8(
	 "compression_level",
	 compression_level,
	 (int8_t) LIBEWF_COMPRESSION_BEST );

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "compression_flags",
	 compression_flags,
	 (uint8_t) LIBEWF_COMPRESS_FLAG_USE_EMPTY_BLOCK_COMPRESSION );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_set_compression_values(
	          handle,
	          LIBEWF_COMPRESSION_FAST,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_compression_values(
	          handle,
	          LIBEWF_COMPRESSION_NONE,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_compression_values(
	          handle,
	          LIBEWF_COMPRESSION_DEFAULT,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test compression error cases
	 */
	result = libewf_handle_set_compression_values(
	          NULL,
	          LIBEWF_COMPRESSION_NONE,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_compression_values(
	          handle,
	          99,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_compression_values(
	          handle,
	          LIBEWF_COMPRESSION_NONE,
	          0x00,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_compression_values(
	          NULL,
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_compression_values(
	          handle,
	          NULL,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_compression_values(
	          handle,
	          &compression_level,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test media_type
	 */
	result = libewf_handle_set_media_type(
	          handle,
	          LIBEWF_MEDIA_TYPE_OPTICAL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_media_type(
	          handle,
	          &media_type,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "media_type",
	 media_type,
	 (uint8_t) LIBEWF_MEDIA_TYPE_OPTICAL );

	result = libewf_handle_set_media_type(
	          handle,
	          LIBEWF_MEDIA_TYPE_REMOVABLE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_media_type(
	          handle,
	          LIBEWF_MEDIA_TYPE_FIXED,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_media_type(
	          handle,
	          LIBEWF_MEDIA_TYPE_MEMORY,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_media_type(
	          handle,
	          LIBEWF_MEDIA_TYPE_SINGLE_FILES,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_set_media_type(
	          NULL,
	          LIBEWF_MEDIA_TYPE_FIXED,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_media_type(
	          NULL,
	          &media_type,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_media_type(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test media_flags
	 */
	result = libewf_handle_set_media_flags(
	          handle,
	          LIBEWF_MEDIA_FLAG_PHYSICAL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_media_flags(
	          handle,
	          &media_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "media_flags",
	 media_flags,
	 (uint8_t) ( LIBEWF_MEDIA_FLAG_PHYSICAL | 0x01 ) );

	result = libewf_handle_set_media_flags(
	          NULL,
	          LIBEWF_MEDIA_FLAG_PHYSICAL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_media_flags(
	          NULL,
	          &media_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_media_flags(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test format
	 */
	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_ENCASE6,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_format(
	          handle,
	          &format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "format",
	 format,
	 (uint8_t) LIBEWF_FORMAT_ENCASE6 );

	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_SMART,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_format(
	          handle,
	          LIBEWF_FORMAT_EWFX,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_format(
	          handle,
	          0xff,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_format(
	          NULL,
	          LIBEWF_FORMAT_ENCASE6,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_format(
	          NULL,
	          &format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_format(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test segment_file_set_identifier
	 */
	result = libewf_handle_set_segment_file_set_identifier(
	          handle,
	          guid_in,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_segment_file_set_identifier(
	          handle,
	          guid_out,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          guid_in,
	          guid_out,
	          16 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_set_segment_file_set_identifier(
	          NULL,
	          guid_in,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_segment_file_set_identifier(
	          handle,
	          NULL,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_segment_file_set_identifier(
	          handle,
	          guid_in,
	          8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_segment_file_set_identifier(
	          NULL,
	          guid_out,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_segment_file_set_identifier(
	          handle,
	          NULL,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_segment_file_set_identifier(
	          handle,
	          guid_out,
	          8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test md5_hash (unset -> 0, set -> 1, get -> 1, double-set -> -1)
	 */
	result = libewf_handle_get_md5_hash(
	          handle,
	          md5_out,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_set_md5_hash(
	          handle,
	          md5_in,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_md5_hash(
	          handle,
	          md5_out,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          md5_in,
	          md5_out,
	          16 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_set_md5_hash(
	          handle,
	          md5_in,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_md5_hash(
	          NULL,
	          md5_out,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_md5_hash(
	          handle,
	          NULL,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_md5_hash(
	          handle,
	          md5_out,
	          8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test sha1_hash (unset -> 0, set -> 1, get -> 1, double-set -> -1)
	 */
	result = libewf_handle_get_sha1_hash(
	          handle,
	          sha1_out,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_set_sha1_hash(
	          handle,
	          sha1_in,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_sha1_hash(
	          handle,
	          sha1_out,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          sha1_in,
	          sha1_out,
	          20 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_set_sha1_hash(
	          handle,
	          sha1_in,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_sha1_hash(
	          NULL,
	          sha1_out,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_sha1_hash(
	          handle,
	          NULL,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_sha1_hash(
	          handle,
	          sha1_out,
	          8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test copy_media_values
	 */
	result = ewf_test_metadata_open_write_handle(
	          &destination,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_copy_media_values(
	          destination,
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_chunk_size(
	          destination,
	          &chunk_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_copy_media_values(
	          NULL,
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_copy_media_values(
	          destination,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = ewf_test_metadata_close_handle(
	          &destination,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_metadata_close_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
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
	if( destination != NULL )
	{
		libewf_handle_free(
		 &destination,
		 NULL );
	}
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests acquiry errors, checksum errors, sessions, and tracks functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_metadata_sector_ranges(
     void )
{
	libcerror_error_t *error     = NULL;
	libewf_handle_t *handle      = NULL;
	uint64_t number_of_sectors   = 0;
	uint64_t start_sector        = 0;
	uint32_t number_of_entries   = 0;
	int result                   = 0;

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )
	libewf_handle_t *read_handle = NULL;
#endif

	result = ewf_test_metadata_open_write_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test acquiry errors
	 */
	result = libewf_handle_get_number_of_acquiry_errors(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 0 );

	result = libewf_handle_append_acquiry_error(
	          handle,
	          100,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_number_of_acquiry_errors(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 1 );

	result = libewf_handle_get_acquiry_error(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "start_sector",
	 start_sector,
	 (uint64_t) 100 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "number_of_sectors",
	 number_of_sectors,
	 (uint64_t) 16 );

	result = libewf_handle_append_acquiry_error(
	          NULL,
	          100,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_acquiry_error(
	          NULL,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_acquiry_error(
	          handle,
	          99,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_acquiry_errors(
	          NULL,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_acquiry_errors(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test checksum errors (missing read IO handle on write handle)
	 */
	result = libewf_handle_get_number_of_checksum_errors(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_append_checksum_error(
	          handle,
	          200,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_checksum_error(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

	result = libewf_handle_initialize(
	          &read_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_read_io_handle_initialize(
	          &( ( (libewf_internal_handle_t *) read_handle )->read_io_handle ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_read_zero_chunk_on_error(
	          read_handle,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_number_of_checksum_errors(
	          read_handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 0 );

	result = libewf_handle_append_checksum_error(
	          read_handle,
	          200,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_number_of_checksum_errors(
	          read_handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 1 );

	result = libewf_handle_get_checksum_error(
	          read_handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "start_sector",
	 start_sector,
	 (uint64_t) 200 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "number_of_sectors",
	 number_of_sectors,
	 (uint64_t) 32 );

	result = libewf_handle_get_checksum_error(
	          read_handle,
	          99,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_free(
	          &read_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	result = libewf_handle_append_checksum_error(
	          NULL,
	          200,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_checksum_error(
	          NULL,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_checksum_error(
	          handle,
	          99,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_checksum_errors(
	          NULL,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_checksum_errors(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test sessions
	 */
	result = libewf_handle_get_number_of_sessions(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 0 );

	result = libewf_handle_append_session(
	          handle,
	          0,
	          500,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_number_of_sessions(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 1 );

	result = libewf_handle_get_session(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "start_sector",
	 start_sector,
	 (uint64_t) 0 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "number_of_sectors",
	 number_of_sectors,
	 (uint64_t) 500 );

	result = libewf_handle_append_session(
	          NULL,
	          0,
	          500,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_session(
	          NULL,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_session(
	          handle,
	          99,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_sessions(
	          NULL,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_sessions(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test tracks
	 */
	result = libewf_handle_get_number_of_tracks(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 0 );

	result = libewf_handle_append_track(
	          handle,
	          0,
	          250,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_number_of_tracks(
	          handle,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "number_of_entries",
	 number_of_entries,
	 (uint32_t) 1 );

	result = libewf_handle_get_track(
	          handle,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "start_sector",
	 start_sector,
	 (uint64_t) 0 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "number_of_sectors",
	 number_of_sectors,
	 (uint64_t) 250 );

	result = libewf_handle_append_track(
	          NULL,
	          0,
	          250,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_track(
	          NULL,
	          0,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_track(
	          handle,
	          99,
	          &start_sector,
	          &number_of_sectors,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_tracks(
	          NULL,
	          &number_of_entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_tracks(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = ewf_test_metadata_close_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests header codepage, date format, and UTF-8 / UTF-16 header values functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_metadata_header_values(
     void )
{
	uint8_t identifier[ 64 ];
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];
	uint16_t utf16_input[ 5 ] = { 't', 'e', 's', 't', 0 };
	uint16_t utf16_date[ 20 ] = {
		'2', '0', '2', '4', ' ', '1', ' ', '1', '5', ' ',
		'1', '0', ' ', '2', '0', ' ', '3', '0', 0, 0 };

	libcerror_error_t *error             = NULL;
	libewf_handle_t *destination         = NULL;
	libewf_handle_t *handle              = NULL;
	size_t identifier_size               = 0;
	size_t string_size                   = 0;
	uint32_t number_of_values            = 0;
	int codepage                         = 0;
	int date_format                      = 0;
	int result                           = 0;

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )
	const char *header_text              =
		"1\n"
		"main\n"
		"c\tn\ta\te\tt\tav\tov\tm\tu\tp\tr\n"
		"CASE-001\tDESC-001\tEXAMINER\tEV-1\tNOTES\t6.0\tLinux\t2024 1 15 10 20 30\t2024 1 15 10 20 30\t\tf\n"
		"\n";
	libewf_handle_t *parse_handle        = NULL;
	libewf_internal_handle_t *int_handle = NULL;
	uint8_t *header_data                 = NULL;
	size_t header_text_size              = 0;
#endif

	result = ewf_test_metadata_open_write_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test header_codepage
	 */
	result = libewf_handle_set_header_codepage(
	          handle,
	          LIBEWF_CODEPAGE_WINDOWS_1252,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_header_codepage(
	          handle,
	          &codepage,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "codepage",
	 codepage,
	 LIBEWF_CODEPAGE_WINDOWS_1252 );

	result = libewf_handle_set_header_codepage(
	          handle,
	          LIBEWF_CODEPAGE_ASCII,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_header_codepage(
	          handle,
	          -1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_header_codepage(
	          NULL,
	          LIBEWF_CODEPAGE_ASCII,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_header_codepage(
	          NULL,
	          &codepage,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_header_codepage(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test header_values_date_format
	 */
	result = libewf_handle_set_header_values_date_format(
	          handle,
	          LIBEWF_DATE_FORMAT_ISO8601,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_header_values_date_format(
	          handle,
	          &date_format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "date_format",
	 date_format,
	 LIBEWF_DATE_FORMAT_ISO8601 );

	result = libewf_handle_set_header_values_date_format(
	          handle,
	          LIBEWF_DATE_FORMAT_DAYMONTH,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_header_values_date_format(
	          handle,
	          LIBEWF_DATE_FORMAT_MONTHDAY,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_header_values_date_format(
	          handle,
	          LIBEWF_DATE_FORMAT_CTIME,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_header_values_date_format(
	          handle,
	          99,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_header_values_date_format(
	          NULL,
	          LIBEWF_DATE_FORMAT_CTIME,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_header_values_date_format(
	          NULL,
	          &date_format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_header_values_date_format(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test setting UTF-8 and UTF-16 header values on write handle
	 */
	result = libewf_handle_set_utf8_header_value(
	          handle,
	          (const uint8_t *) "case_number",
	          11,
	          (const uint8_t *) "CASE-001",
	          8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_utf8_header_value(
	          handle,
	          (const uint8_t *) "acquiry_date",
	          12,
	          (const uint8_t *) "2024 1 15 10 20 30",
	          18,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_utf16_header_value(
	          handle,
	          (const uint8_t *) "description",
	          11,
	          utf16_input,
	          4,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_utf16_header_value(
	          handle,
	          (const uint8_t *) "system_date",
	          11,
	          utf16_date,
	          18,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_number_of_header_values(
	          handle,
	          &number_of_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_values",
	 (int) number_of_values,
	 0 );

	result = libewf_handle_get_header_value_identifier_size(
	          handle,
	          0,
	          &identifier_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "identifier_size",
	 (int) identifier_size,
	 0 );

	result = libewf_handle_get_header_value_identifier(
	          handle,
	          0,
	          identifier,
	          sizeof( identifier ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

	result = ewf_test_metadata_open_write_handle(
	          &parse_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	int_handle       = (libewf_internal_handle_t *) parse_handle;
	header_text_size = narrow_string_length(
	                    header_text ) + 1;

	header_data = (uint8_t *) memory_allocate(
	                           header_text_size );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header_data",
	 header_data );

	if( memory_copy(
	     header_data,
	     header_text,
	     header_text_size ) == NULL )
	{
		memory_free(
		 header_data );

		ewf_test_metadata_close_handle(
		 &parse_handle,
		 NULL );

		goto on_error;
	}
	int_handle->header_sections->header      = header_data;
	int_handle->header_sections->header_size = header_text_size;

	result = libewf_handle_get_utf8_header_value_size(
	          parse_handle,
	          (const uint8_t *) "case_number",
	          11,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 9 );

	result = libewf_handle_get_utf8_header_value(
	          parse_handle,
	          (const uint8_t *) "case_number",
	          11,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          "CASE-001",
	          9 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_get_utf16_header_value_size(
	          parse_handle,
	          (const uint8_t *) "description",
	          11,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_utf16_header_value(
	          parse_handle,
	          (const uint8_t *) "description",
	          11,
	          utf16_string,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test compression_type alias
	 */
	result = libewf_handle_get_utf8_header_value_size(
	          parse_handle,
	          (const uint8_t *) "compression_type",
	          16,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_utf8_header_value(
	          parse_handle,
	          (const uint8_t *) "compression_type",
	          16,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_utf16_header_value_size(
	          parse_handle,
	          (const uint8_t *) "compression_type",
	          16,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_utf16_header_value(
	          parse_handle,
	          (const uint8_t *) "compression_type",
	          16,
	          utf16_string,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test date header value retrieval in UTF-8 and UTF-16
	 */
	result = libewf_handle_get_utf8_header_value_size(
	          parse_handle,
	          (const uint8_t *) "acquiry_date",
	          12,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_utf8_header_value(
	          parse_handle,
	          (const uint8_t *) "acquiry_date",
	          12,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_utf16_header_value_size(
	          parse_handle,
	          (const uint8_t *) "system_date",
	          11,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_utf16_header_value(
	          parse_handle,
	          (const uint8_t *) "system_date",
	          11,
	          utf16_string,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_metadata_close_handle(
	          &parse_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	/* Test non-existent header value returns 0
	 */
	result = libewf_handle_get_utf8_header_value_size(
	          handle,
	          (const uint8_t *) "nonexistent",
	          11,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_get_utf8_header_value(
	          handle,
	          (const uint8_t *) "nonexistent",
	          11,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_get_utf16_header_value_size(
	          handle,
	          (const uint8_t *) "nonexistent",
	          11,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_get_utf16_header_value(
	          handle,
	          (const uint8_t *) "nonexistent",
	          11,
	          utf16_string,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test copy_header_values
	 */
	result = ewf_test_metadata_open_write_handle(
	          &destination,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_copy_header_values(
	          destination,
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_copy_header_values(
	          NULL,
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_copy_header_values(
	          destination,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test error cases for header value functions
	 */
	result = libewf_handle_get_number_of_header_values(
	          NULL,
	          &number_of_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_header_values(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_header_value_identifier_size(
	          NULL,
	          0,
	          &identifier_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_header_value_identifier(
	          NULL,
	          0,
	          identifier,
	          sizeof( identifier ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_utf8_header_value_size(
	          NULL,
	          (const uint8_t *) "case_number",
	          11,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_utf8_header_value(
	          NULL,
	          (const uint8_t *) "case_number",
	          11,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_utf8_header_value(
	          NULL,
	          (const uint8_t *) "case_number",
	          11,
	          (const uint8_t *) "CASE-001",
	          8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_utf16_header_value_size(
	          NULL,
	          (const uint8_t *) "description",
	          11,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_utf16_header_value(
	          NULL,
	          (const uint8_t *) "description",
	          11,
	          utf16_string,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_utf16_header_value(
	          NULL,
	          (const uint8_t *) "description",
	          11,
	          utf16_input,
	          4,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = ewf_test_metadata_close_handle(
	          &destination,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_metadata_close_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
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
	if( destination != NULL )
	{
		libewf_handle_free(
		 &destination,
		 NULL );
	}
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests UTF-8 and UTF-16 hash value functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_metadata_hash_values(
     void )
{
	uint8_t md5_in[ 16 ] = {
		0xd4, 0x1d, 0x8c, 0xd9, 0x8f, 0x00, 0xb2, 0x04,
		0xe9, 0x80, 0x09, 0x98, 0xec, 0xf8, 0x42, 0x7e };
	uint8_t sha1_in[ 20 ] = {
		0xda, 0x39, 0xa3, 0xee, 0x5e, 0x6b, 0x4b, 0x0d,
		0x32, 0x55, 0xbf, 0xef, 0x95, 0x60, 0x18, 0x90,
		0xaf, 0xd8, 0x07, 0x09 };
	uint8_t identifier[ 64 ];
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];
	uint16_t utf16_sha1[ 41 ] = {
		'd', 'a', '3', '9', 'a', '3', 'e', 'e',
		'5', 'e', '6', 'b', '4', 'b', '0', 'd',
		'3', '2', '5', '5', 'b', 'f', 'e', 'f',
		'9', '5', '6', '0', '1', '8', '9', '0',
		'a', 'f', 'd', '8', '0', '7', '0', '9', 0 };

	libcerror_error_t *error  = NULL;
	libewf_handle_t *handle   = NULL;
	size_t identifier_size    = 0;
	size_t string_size        = 0;
	uint32_t number_of_values = 0;
	int result                = 0;

	result = ewf_test_metadata_open_write_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test setting and retrieving UTF-8 MD5 and UTF-16 SHA1 hash values
	 */
	result = libewf_handle_set_md5_hash(
	          handle,
	          md5_in,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_sha1_hash(
	          handle,
	          sha1_in,
	          20,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_set_utf8_hash_value(
	          handle,
	          (const uint8_t *) "MD5",
	          3,
	          (const uint8_t *) "d41d8cd98f00b204e9800998ecf8427e",
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_number_of_hash_values(
	          handle,
	          &number_of_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_values",
	 (int) number_of_values,
	 0 );

	result = libewf_handle_get_hash_value_identifier_size(
	          handle,
	          0,
	          &identifier_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_hash_value_identifier(
	          handle,
	          0,
	          identifier,
	          sizeof( identifier ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_utf8_hash_value_size(
	          handle,
	          (const uint8_t *) "MD5",
	          3,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 33 );

	result = libewf_handle_get_utf8_hash_value(
	          handle,
	          (const uint8_t *) "MD5",
	          3,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          "d41d8cd98f00b204e9800998ecf8427e",
	          33 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test setting and retrieving UTF-16 SHA1 hash value
	 */
	result = libewf_handle_set_utf16_hash_value(
	          handle,
	          (const uint8_t *) "SHA1",
	          4,
	          utf16_sha1,
	          40,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_utf16_hash_value_size(
	          handle,
	          (const uint8_t *) "SHA1",
	          4,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 41 );

	result = libewf_handle_get_utf16_hash_value(
	          handle,
	          (const uint8_t *) "SHA1",
	          4,
	          utf16_string,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test non-existent hash value returns 0
	 */
	result = libewf_handle_get_utf8_hash_value_size(
	          handle,
	          (const uint8_t *) "SHA256",
	          6,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_get_utf8_hash_value(
	          handle,
	          (const uint8_t *) "SHA256",
	          6,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_get_utf16_hash_value_size(
	          handle,
	          (const uint8_t *) "SHA256",
	          6,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_handle_get_utf16_hash_value(
	          handle,
	          (const uint8_t *) "SHA256",
	          6,
	          utf16_string,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libewf_handle_get_number_of_hash_values(
	          NULL,
	          &number_of_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_number_of_hash_values(
	          handle,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_hash_value_identifier_size(
	          NULL,
	          0,
	          &identifier_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_hash_value_identifier(
	          NULL,
	          0,
	          identifier,
	          sizeof( identifier ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_utf8_hash_value_size(
	          NULL,
	          (const uint8_t *) "MD5",
	          3,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_utf8_hash_value(
	          NULL,
	          (const uint8_t *) "MD5",
	          3,
	          utf8_string,
	          sizeof( utf8_string ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_utf8_hash_value(
	          NULL,
	          (const uint8_t *) "MD5",
	          3,
	          (const uint8_t *) "d41d8cd98f00b204e9800998ecf8427e",
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_utf16_hash_value_size(
	          NULL,
	          (const uint8_t *) "SHA1",
	          4,
	          &string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_utf16_hash_value(
	          NULL,
	          (const uint8_t *) "SHA1",
	          4,
	          utf16_string,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libewf_handle_set_utf16_hash_value(
	          NULL,
	          (const uint8_t *) "SHA1",
	          4,
	          utf16_sha1,
	          40,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = ewf_test_metadata_close_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests internal libewf_handle_parse_header_values and libewf_handle_parse_hash_values functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_metadata_parse_values(
     void )
{
	libcerror_error_t *error = NULL;
	libewf_handle_t *handle  = NULL;
	int result               = 0;

	result = ewf_test_metadata_open_write_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_parse_header_values(
	          (libewf_internal_handle_t *) handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_parse_header_values(
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_parse_hash_values(
	          (libewf_internal_handle_t *) handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_parse_hash_values(
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = ewf_test_metadata_close_handle(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

#endif /* defined( HAVE_WRITE_SUPPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc EWF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] EWF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc EWF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] EWF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	EWF_TEST_UNREFERENCED_PARAMETER( argc )
	EWF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_WRITE_SUPPORT )

	EWF_TEST_RUN(
	 "ewf_test_metadata_media_geometry",
	 ewf_test_metadata_media_geometry );

	EWF_TEST_RUN(
	 "ewf_test_metadata_media_attributes",
	 ewf_test_metadata_media_attributes );

	EWF_TEST_RUN(
	 "ewf_test_metadata_sector_ranges",
	 ewf_test_metadata_sector_ranges );

	EWF_TEST_RUN(
	 "ewf_test_metadata_header_values",
	 ewf_test_metadata_header_values );

	EWF_TEST_RUN(
	 "ewf_test_metadata_hash_values",
	 ewf_test_metadata_hash_values );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

	EWF_TEST_RUN(
	 "ewf_test_metadata_parse_values",
	 ewf_test_metadata_parse_values );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

#endif /* defined( HAVE_WRITE_SUPPORT ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_WRITE_SUPPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
