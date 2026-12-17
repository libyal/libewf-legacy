/*
 * Library section type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "ewf_test_functions.h"
#include "ewf_test_libbfio.h"
#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"
#include "ewf_test_unused.h"

#include "../libewf/ewf_definitions.h"
#include "../libewf/ewf_ltree.h"
#include "../libewf/ewf_section.h"
#include "../libewf/libewf_checksum.h"
#include "../libewf/libewf_section.h"

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests the libewf_section_test_zero function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_test_zero(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t buffer[ 16 ]     = { 0 };
	int result               = 0;

	/* Test regular cases
	 */
	result = libewf_section_test_zero(
	          buffer,
	          sizeof( buffer ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	buffer[ 8 ] = (uint8_t) 0x01;

	result = libewf_section_test_zero(
	          buffer,
	          sizeof( buffer ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_test_zero(
	          buffer,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_section_test_zero(
	          NULL,
	          sizeof( buffer ),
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

	result = libewf_section_test_zero(
	          buffer,
	          (size_t) SSIZE_MAX + 1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libewf_section_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libewf_section_t *section       = NULL;
	int result                      = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libewf_section_initialize(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_free(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_section_initialize(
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

	section = (libewf_section_t *) 0x12345678UL;

	result = libewf_section_initialize(
	          &section,
	          &error );

	section = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libewf_section_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_section_initialize(
		          &section,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( section != NULL )
			{
				libewf_section_free(
				 &section,
				 NULL );
			}
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "section",
			 section );

			EWF_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libewf_section_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = libewf_section_initialize(
		          &section,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( section != NULL )
			{
				libewf_section_free(
				 &section,
				 NULL );
			}
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "section",
			 section );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libewf_section_free(
		 &section,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_section_free function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_section_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libewf_section_clone function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_clone(
     void )
{
	libcerror_error_t *error              = NULL;
	libewf_section_t *destination_section = NULL;
	libewf_section_t *source_section      = NULL;
	int result                            = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 1;
	int test_number                       = 0;
#endif

	/* Initialize test
	 */
	result = libewf_section_initialize(
	          &source_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "source_section",
	 source_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_section_clone(
	          &destination_section,
	          source_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_section",
	 destination_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "type_length",
	 (int) destination_section->type_length,
	 (int) source_section->type_length );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "start_offset",
	 (int64_t) destination_section->start_offset,
	 (int64_t) source_section->start_offset );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "end_offset",
	 (int64_t) destination_section->end_offset,
	 (int64_t) source_section->end_offset );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) destination_section->size,
	 (uint64_t) source_section->size );

	result = libewf_section_free(
	          &destination_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_section",
	 destination_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_clone(
	          &destination_section,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_section",
	 destination_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_section_clone(
	          NULL,
	          source_section,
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

	destination_section = (libewf_section_t *) 0x12345678UL;

	result = libewf_section_clone(
	          &destination_section,
	          source_section,
	          &error );

	destination_section = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libewf_section_clone with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_section_clone(
		          &destination_section,
		          source_section,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( destination_section != NULL )
			{
				libewf_section_free(
				 &destination_section,
				 NULL );
			}
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "destination_section",
			 destination_section );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libewf_section_free(
	          &source_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "source_section",
	 source_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( destination_section != NULL )
	{
		libewf_section_free(
		 &destination_section,
		 NULL );
	}
	if( source_section != NULL )
	{
		libewf_section_free(
		 &source_section,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_section_set_values function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_set_values(
     void )
{
	uint8_t type[ 17 ] = {
		'h', 'e', 'a', 'd', 'e', 'r', 0 };

	libcerror_error_t *error = NULL;
	libewf_section_t *section = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libewf_section_initialize(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_section_set_values(
	          section,
	          type,
	          6,
	          (off64_t) 0,
	          (size64_t) 4096,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "type_length",
	 section->type_length,
	 (size_t) 6 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "type",
	 ( memory_compare(
	    section->type,
	    "header",
	    6 ) == 0 ? 1 : 0 ),
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "type terminator",
	 section->type[ 6 ],
	 0 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "start_offset",
	 (int64_t) section->start_offset,
	 (int64_t) 0 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "end_offset",
	 (int64_t) section->end_offset,
	 (int64_t) 4096 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) section->size,
	 (uint64_t) 4096 );

	/* Test error cases
	 */
	result = libewf_section_set_values(
	          NULL,
	          type,
	          6,
	          (off64_t) 0,
	          (size64_t) 4096,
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

	result = libewf_section_set_values(
	          section,
	          NULL,
	          6,
	          (off64_t) 0,
	          (size64_t) 4096,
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

	result = libewf_section_set_values(
	          section,
	          type,
	          0,
	          (off64_t) 0,
	          (size64_t) 4096,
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

	result = libewf_section_set_values(
	          section,
	          type,
	          17,
	          (off64_t) 0,
	          (size64_t) 4096,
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

	result = libewf_section_set_values(
	          section,
	          type,
	          6,
	          (off64_t) -1,
	          (size64_t) 4096,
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

	result = libewf_section_set_values(
	          section,
	          type,
	          6,
	          (off64_t) 0,
	          (size64_t) INT64_MAX + 1,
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

	/* Clean up
	 */
	result = libewf_section_free(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( section != NULL )
	{
		libewf_section_free(
		 &section,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_section_start_read function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_start_read(
     void )
{
	ewf_section_start_t section_start;

	libcerror_error_t *error        = NULL;
	libbfio_pool_t *file_io_pool    = NULL;
	libewf_section_t *section       = NULL;
	ssize_t read_count              = 0;
	uint32_t calculated_checksum     = 0;
	uint8_t data[ 512 ]             = { 0 };
	int result                      = 0;

	/* Test error cases
	 */
	result = libewf_section_start_read(
	          NULL,
	          NULL,
	          0,
	          (off64_t) 0,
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

	/* Test libewf_section_start_read with data too small
	 */
	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          data,
	          16,
	          LIBBFIO_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_section_initialize(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libewf_section_start_read(
	              section,
	              file_io_pool,
	              0,
	              (off64_t) 0,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_free(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	if( memory_set(
	     &section_start,
	     0,
	     sizeof( ewf_section_start_t ) ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     section_start.type,
	     "header",
	     6 ) == NULL )
	{
		goto on_error;
	}

	byte_stream_copy_from_uint64_little_endian(
	 section_start.next_offset,
	 (uint64_t) 0x0000000000001000 );

	byte_stream_copy_from_uint64_little_endian(
	 section_start.size,
	 (uint64_t) 0x0000000000001000 );

	if( libewf_checksum_calculate_adler32(
	     &calculated_checksum,
	     (uint8_t *) &section_start,
	     sizeof( ewf_section_start_t ) - sizeof( uint32_t ),
	     1,
	     &error ) != 1 )
	{
		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		goto on_error;
	}
	byte_stream_copy_from_uint32_little_endian(
	 section_start.checksum,
	 calculated_checksum );

	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          data,
	          sizeof( data ),
	          LIBBFIO_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_section_initialize(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_copy(
	     data,
	     &section_start,
	     sizeof( ewf_section_start_t ) ) == NULL )
	{
		goto on_error;
	}

	read_count = libewf_section_start_read(
	              section,
	              file_io_pool,
	              0,
	              (off64_t) 0,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( ewf_section_start_t ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "type_length",
	 section->type_length,
	 (size_t) 6 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "type",
	 ( memory_compare(
	    section->type,
	    "header",
	    6 ) == 0 ? 1 : 0 ),
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "start_offset",
	 (int64_t) section->start_offset,
	 (int64_t) 0 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "end_offset",
	 (int64_t) section->end_offset,
	 (int64_t) 0x1000 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) section->size,
	 (uint64_t) 0x1000 );

	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_free(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libewf_section_start_read with a mismatching checksum
	 */
	data[ sizeof( ewf_section_start_t ) - 1 ] ^= 0xFF;

	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          data,
	          sizeof( data ),
	          LIBBFIO_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_section_initialize(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libewf_section_start_read(
	              section,
	              file_io_pool,
	              0,
	              (off64_t) 0,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_free(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		ewf_test_close_file_io_pool(
		 &file_io_pool,
		 NULL );
	}
	if( section != NULL )
	{
		libewf_section_free(
		 &section,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_section_start_write function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_start_write(
     void )
{
	uint8_t type[ 17 ] = {
		'h', 'e', 'a', 'd', 'e', 'r', 0 };

	libcerror_error_t *error           = NULL;
	libbfio_pool_t *file_io_pool        = NULL;
	libewf_section_t *destination_section = NULL;
	libewf_section_t *source_section       = NULL;
	ssize_t write_count                    = 0;
	ssize_t read_count                     = 0;
	uint8_t data[ 512 ]                   = { 0 };
	int result                             = 0;

	/* Test error cases
	 */
	result = libewf_section_start_write(
	          NULL,
	          NULL,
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

	/* Test regular cases
	 */
	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          data,
	          sizeof( data ),
	          ( LIBBFIO_OPEN_READ | LIBBFIO_OPEN_WRITE ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_section_initialize(
	          &source_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "source_section",
	 source_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_set_values(
	          source_section,
	          type,
	          6,
	          (off64_t) 0,
	          (size64_t) 4096,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libewf_section_start_write(
	               source_section,
	               file_io_pool,
	               0,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) sizeof( ewf_section_start_t ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_initialize(
	          &destination_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_section",
	 destination_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libewf_section_start_read(
	              destination_section,
	              file_io_pool,
	              0,
	              (off64_t) 0,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( ewf_section_start_t ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "type_length",
	 destination_section->type_length,
	 (size_t) 6 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "end_offset",
	 (int64_t) destination_section->end_offset,
	 (int64_t) 4096 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) destination_section->size,
	 (uint64_t) 4096 );

	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_free(
	          &source_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "source_section",
	 source_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_free(
	          &destination_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_section",
	 destination_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		ewf_test_close_file_io_pool(
		 &file_io_pool,
		 NULL );
	}
	if( destination_section != NULL )
	{
		libewf_section_free(
		 &destination_section,
		 NULL );
	}
	if( source_section != NULL )
	{
		libewf_section_free(
		 &source_section,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_section_last_write function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_last_write(
     void )
{
	uint8_t type[ 5 ] = {
		'n', 'e', 'x', 't', 0 };

	libcerror_error_t *error        = NULL;
	libbfio_pool_t *file_io_pool    = NULL;
	libewf_section_t *section       = NULL;
	libewf_section_t *read_section  = NULL;
	ssize_t write_count             = 0;
	ssize_t read_count              = 0;
	uint8_t data[ 512 ]             = { 0 };
	int result                      = 0;

	/* Test error cases
	 */
	result = libewf_section_last_write(
	          NULL,
	          NULL,
	          0,
	          type,
	          4,
	          (off64_t) 0,
	          EWF_FORMAT_S01,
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

	/* Test regular cases
	 */
	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          data,
	          sizeof( data ),
	          ( LIBBFIO_OPEN_READ | LIBBFIO_OPEN_WRITE ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_section_initialize(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = libewf_section_last_write(
	               section,
	               file_io_pool,
	               0,
	               type,
	               4,
	               (off64_t) 0,
	               EWF_FORMAT_S01,
	               &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) sizeof( ewf_section_start_t ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_initialize(
	          &read_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "read_section",
	 read_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libewf_section_start_read(
	              read_section,
	              file_io_pool,
	              0,
	              (off64_t) 0,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( ewf_section_start_t ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "type_length",
	 read_section->type_length,
	 (size_t) 4 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "type",
	 ( memory_compare(
	    read_section->type,
	    "next",
	    4 ) == 0 ? 1 : 0 ),
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) read_section->size,
	 (uint64_t) sizeof( ewf_section_start_t ) );

	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_free(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_section_free(
	          &read_section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "read_section",
	 read_section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		ewf_test_close_file_io_pool(
		 &file_io_pool,
		 NULL );
	}
	if( read_section != NULL )
	{
		libewf_section_free(
		 &read_section,
		 NULL );
	}
	if( section != NULL )
	{
		libewf_section_free(
		 &section,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_section_ltree_read function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_ltree_read(
     void )
{
	uint8_t ltree_buffer[ sizeof( ewf_ltree_header_t ) + 16 ] = { 0 };

	libcerror_error_t *error     = NULL;
	libbfio_pool_t *file_io_pool = NULL;
	libewf_section_t *section    = NULL;
	uint8_t *cached_ltree_data   = NULL;
	size_t cached_ltree_size     = 0;
	ssize_t read_count           = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libewf_section_initialize(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "section",
	 section );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_copy_from_uint32_little_endian(
	 &( ltree_buffer[ 16 ] ),
	 (uint32_t) 16 );

	ltree_buffer[ sizeof( ewf_ltree_header_t ) ] = (uint8_t) 'A';

	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          ltree_buffer,
	          sizeof( ltree_buffer ),
	          LIBBFIO_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	read_count = libewf_section_ltree_read(
	              NULL,
	              file_io_pool,
	              0,
	              &cached_ltree_data,
	              &cached_ltree_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_ltree_read(
	              section,
	              file_io_pool,
	              0,
	              NULL,
	              &cached_ltree_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_ltree_read(
	              section,
	              file_io_pool,
	              0,
	              &cached_ltree_data,
	              NULL,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Section too small for ltree header
	 */
	section->size = sizeof( ewf_section_start_t ) + 8;

	read_count = libewf_section_ltree_read(
	              section,
	              file_io_pool,
	              0,
	              &cached_ltree_data,
	              &cached_ltree_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular case
	 */
	section->size = sizeof( ewf_section_start_t ) + sizeof( ltree_buffer );

	read_count = libewf_section_ltree_read(
	              section,
	              file_io_pool,
	              0,
	              &cached_ltree_data,
	              &cached_ltree_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( ltree_buffer ) );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "cached_ltree_data",
	 cached_ltree_data );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "cached_ltree_size",
	 cached_ltree_size,
	 (size_t) 16 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read again when cached_ltree_data is already populated
	 */
	result = libbfio_pool_seek_offset(
	          file_io_pool,
	          0,
	          0,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libewf_section_ltree_read(
	              section,
	              file_io_pool,
	              0,
	              &cached_ltree_data,
	              &cached_ltree_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( ltree_buffer ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	memory_free(
	 cached_ltree_data );

	cached_ltree_data = NULL;

	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_section_free(
	          &section,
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
	if( cached_ltree_data != NULL )
	{
		memory_free(
		 cached_ltree_data );
	}
	if( file_io_pool != NULL )
	{
		ewf_test_close_file_io_pool(
		 &file_io_pool,
		 NULL );
	}
	if( section != NULL )
	{
		libewf_section_free(
		 &section,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_section_delta_chunk_read function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_section_delta_chunk_read(
     void )
{
	uint8_t checksum_buffer[ 4 ] = { 0 };
	uint8_t chunk_buffer[ 64 ]   = { 0 };
	uint8_t data[ 512 ]          = { 0 };

	libcerror_error_t *error     = NULL;
	libbfio_pool_t *file_io_pool = NULL;
	libewf_section_t *section    = NULL;
	ssize_t read_count           = 0;
	ssize_t write_count          = 0;
	uint32_t chunk_checksum      = 0x12345678UL;
	uint32_t chunk_index         = 0;
	uint32_t chunk_size          = 0;
	int result                   = 0;

	/* Initialize test
	 */
	result = libewf_section_initialize(
	          &section,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_open_file_io_pool(
	          &file_io_pool,
	          data,
	          sizeof( data ),
	          LIBBFIO_OPEN_READ_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Write a valid delta chunk section
	 */
	write_count = libewf_section_delta_chunk_write(
	               section,
	               file_io_pool,
	               0,
	               0,
	               2,
	               chunk_buffer,
	               sizeof( chunk_buffer ),
	               checksum_buffer,
	               &chunk_checksum,
	               1,
	               &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libewf_section_delta_chunk_read(
	              NULL,
	              file_io_pool,
	              0,
	              &chunk_index,
	              &chunk_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_delta_chunk_read(
	              section,
	              file_io_pool,
	              0,
	              NULL,
	              &chunk_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libewf_section_delta_chunk_read(
	              section,
	              file_io_pool,
	              0,
	              &chunk_index,
	              NULL,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Seek to delta chunk header right after section start and read
	 */
	result = libbfio_pool_seek_offset(
	          file_io_pool,
	          0,
	          (off64_t) sizeof( ewf_section_start_t ),
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) sizeof( ewf_section_start_t ) );

	read_count = libewf_section_delta_chunk_read(
	              section,
	              file_io_pool,
	              0,
	              &chunk_index,
	              &chunk_size,
	              &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "chunk_index",
	 chunk_index,
	 (uint32_t) 2 );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "chunk_size",
	 chunk_size,
	 (uint32_t) ( sizeof( chunk_buffer ) + sizeof( uint32_t ) ) );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Corrupt checksum and verify failure
	 */
	data[ sizeof( ewf_section_start_t ) + 14 ] ^= 0xff;

	result = libbfio_pool_seek_offset(
	          file_io_pool,
	          0,
	          (off64_t) sizeof( ewf_section_start_t ),
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) sizeof( ewf_section_start_t ) );

	read_count = libewf_section_delta_chunk_read(
	              section,
	              file_io_pool,
	              0,
	              &chunk_index,
	              &chunk_size,
	              &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = ewf_test_close_file_io_pool(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_section_free(
	          &section,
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
	if( file_io_pool != NULL )
	{
		ewf_test_close_file_io_pool(
		 &file_io_pool,
		 NULL );
	}
	if( section != NULL )
	{
		libewf_section_free(
		 &section,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

	EWF_TEST_RUN(
	 "libewf_section_test_zero",
	 ewf_test_section_test_zero );

	EWF_TEST_RUN(
	 "libewf_section_initialize",
	 ewf_test_section_initialize );

	EWF_TEST_RUN(
	 "libewf_section_free",
	 ewf_test_section_free );

	EWF_TEST_RUN(
	 "libewf_section_clone",
	 ewf_test_section_clone );

	EWF_TEST_RUN(
	 "libewf_section_set_values",
	 ewf_test_section_set_values );

	EWF_TEST_RUN(
	 "libewf_section_start_read",
	 ewf_test_section_start_read );

	EWF_TEST_RUN(
	 "libewf_section_start_write",
	 ewf_test_section_start_write );

	EWF_TEST_RUN(
	 "libewf_section_last_write",
	 ewf_test_section_last_write );

	EWF_TEST_RUN(
	 "libewf_section_ltree_read",
	 ewf_test_section_ltree_read );

	EWF_TEST_RUN(
	 "libewf_section_delta_chunk_read",
	 ewf_test_section_delta_chunk_read );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
