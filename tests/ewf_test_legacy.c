/*
 * Library legacy functions test program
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

#define LIBEWF_DEPRECATED

#include <common.h>
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_macros.h"
#include "ewf_test_unused.h"

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests the libewf_get_flags_read, libewf_get_flags_read_write, libewf_get_flags_write and
 * libewf_get_flags_write_resume functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_get_flags(
     void )
{
	uint8_t flags = 0;

	flags = libewf_get_flags_read();

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "flags",
	 flags,
	 LIBEWF_ACCESS_FLAG_READ );

	flags = libewf_get_flags_read_write();

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "flags",
	 flags,
	 (uint8_t) ( LIBEWF_ACCESS_FLAG_READ | LIBEWF_ACCESS_FLAG_WRITE ) );

	flags = libewf_get_flags_write();

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "flags",
	 flags,
	 LIBEWF_ACCESS_FLAG_WRITE );

	flags = libewf_get_flags_write_resume();

	EWF_TEST_ASSERT_EQUAL_UINT8(
	 "flags",
	 flags,
	 (uint8_t) ( LIBEWF_ACCESS_FLAG_WRITE | LIBEWF_ACCESS_FLAG_RESUME ) );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libewf_handle_add_acquiry_error function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_add_acquiry_error(
     void )
{
	libcerror_error_t *error   = NULL;
	libewf_handle_t *handle    = NULL;
	uint64_t start_sector      = (uint64_t) 0;
	uint64_t number_of_sectors = (uint64_t) 512;
	int result                 = 0;

	/* Initialize test
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_handle_add_acquiry_error(
	          handle,
	          start_sector,
	          number_of_sectors,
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
	result = libewf_handle_add_acquiry_error(
	          NULL,
	          start_sector,
	          number_of_sectors,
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
	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_handle_add_session function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_add_session(
     void )
{
	libcerror_error_t *error   = NULL;
	libewf_handle_t *handle    = NULL;
	uint64_t start_sector      = (uint64_t) 0;
	uint64_t number_of_sectors = (uint64_t) 512;
	int result                 = 0;

	/* Initialize test
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_handle_add_session(
	          handle,
	          start_sector,
	          number_of_sectors,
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
	result = libewf_handle_add_session(
	          NULL,
	          start_sector,
	          number_of_sectors,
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
	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_handle_set_maximum_amount_of_open_handles function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_set_maximum_amount_of_open_handles(
     void )
{
	libcerror_error_t *error           = NULL;
	libewf_handle_t *handle            = NULL;
	int maximum_amount_of_open_handles = 4;
	int result                         = 0;

	/* Initialize test
	 */
	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_handle_set_maximum_amount_of_open_handles(
	          handle,
	          maximum_amount_of_open_handles,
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
	result = libewf_handle_set_maximum_amount_of_open_handles(
	          NULL,
	          maximum_amount_of_open_handles,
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
	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_handle_add_crc_error function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_add_crc_error(
     void )
{
	libcerror_error_t *error   = NULL;
	uint64_t start_sector      = (uint64_t) 0;
	uint64_t number_of_sectors = (uint64_t) 512;
	int result                 = 0;

	/* Test error cases
	 */
	result = libewf_handle_add_crc_error(
	          NULL,
	          start_sector,
	          number_of_sectors,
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

/* Tests the libewf_handle_get_segment_file_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_segment_file_size(
     void )
{
	libcerror_error_t *error   = NULL;
	size64_t segment_file_size = 0;
	int result                 = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_segment_file_size(
	          NULL,
	          (size64_t *) &segment_file_size,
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

/* Tests the libewf_handle_set_segment_file_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_set_segment_file_size(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_handle_set_segment_file_size(
	          NULL,
	          (size64_t) 0,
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

/* Tests the libewf_handle_get_delta_segment_file_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_delta_segment_file_size(
     void )
{
	libcerror_error_t *error         = NULL;
	size64_t delta_segment_file_size = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_delta_segment_file_size(
	          NULL,
	          (size64_t *) &delta_segment_file_size,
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

/* Tests the libewf_handle_set_delta_segment_file_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_set_delta_segment_file_size(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_handle_set_delta_segment_file_size(
	          NULL,
	          (size64_t) 0,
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

/* Tests the libewf_handle_get_amount_of_sectors function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_amount_of_sectors(
     void )
{
	libcerror_error_t *error   = NULL;
	uint64_t amount_of_sectors = 0;
	int result                 = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_amount_of_sectors(
	          NULL,
	          (uint64_t *) &amount_of_sectors,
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

/* Tests the libewf_handle_get_write_amount_of_chunks function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_write_amount_of_chunks(
     void )
{
	libcerror_error_t *error  = NULL;
	uint32_t amount_of_chunks = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_write_amount_of_chunks(
	          NULL,
	          (uint32_t *) &amount_of_chunks,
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

/* Tests the libewf_handle_set_read_wipe_chunk_on_error function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_set_read_wipe_chunk_on_error(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_handle_set_read_wipe_chunk_on_error(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libewf_handle_get_amount_of_acquiry_errors function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_amount_of_acquiry_errors(
     void )
{
	libcerror_error_t *error  = NULL;
	uint32_t amount_of_errors = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_amount_of_acquiry_errors(
	          NULL,
	          (uint32_t *) &amount_of_errors,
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

/* Tests the libewf_handle_get_number_of_crc_errors function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_number_of_crc_errors(
     void )
{
	libcerror_error_t *error  = NULL;
	uint32_t number_of_errors = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_number_of_crc_errors(
	          NULL,
	          (uint32_t *) &number_of_errors,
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

/* Tests the libewf_handle_get_amount_of_crc_errors function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_amount_of_crc_errors(
     void )
{
	libcerror_error_t *error  = NULL;
	uint32_t amount_of_errors = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_amount_of_crc_errors(
	          NULL,
	          (uint32_t *) &amount_of_errors,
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

/* Tests the libewf_handle_get_crc_error function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_crc_error(
     void )
{
	libcerror_error_t *error   = NULL;
	uint64_t start_sector      = 0;
	uint64_t number_of_sectors = 0;
	int result                 = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_crc_error(
	          NULL,
	          0,
	          (uint64_t *) &start_sector,
	          (uint64_t *) &number_of_sectors,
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

/* Tests the libewf_handle_get_amount_of_sessions function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_amount_of_sessions(
     void )
{
	libcerror_error_t *error    = NULL;
	uint32_t amount_of_sessions = 0;
	int result                  = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_amount_of_sessions(
	          NULL,
	          (uint32_t *) &amount_of_sessions,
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

/* Tests the libewf_handle_get_amount_of_header_values function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_amount_of_header_values(
     void )
{
	libcerror_error_t *error  = NULL;
	uint32_t amount_of_values = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_amount_of_header_values(
	          NULL,
	          (uint32_t *) &amount_of_values,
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

/* Tests the libewf_handle_get_header_value_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_header_value_size(
     void )
{
	libcerror_error_t *error = NULL;
	size_t value_size        = 0;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_header_value_size(
	          NULL,
	          (uint8_t *) "case_number",
	          11,
	          (size_t *) &value_size,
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

/* Tests the libewf_handle_get_header_value function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_header_value(
     void )
{
	libcerror_error_t *error   = NULL;
	uint8_t value_string[ 16 ] = { 0 };
	int result                 = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_header_value(
	          NULL,
	          (uint8_t *) "case_number",
	          11,
	          value_string,
	          16,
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

/* Tests the libewf_handle_set_header_value function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_set_header_value(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_handle_set_header_value(
	          NULL,
	          (uint8_t *) "case_number",
	          11,
	          (uint8_t *) "value",
	          5,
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

/* Tests the libewf_handle_get_amount_of_hash_values function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_amount_of_hash_values(
     void )
{
	libcerror_error_t *error  = NULL;
	uint32_t amount_of_values = 0;
	int result                = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_amount_of_hash_values(
	          NULL,
	          (uint32_t *) &amount_of_values,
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

/* Tests the libewf_handle_get_hash_value_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_hash_value_size(
     void )
{
	libcerror_error_t *error = NULL;
	size_t value_size        = 0;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_hash_value_size(
	          NULL,
	          (uint8_t *) "MD5",
	          3,
	          (size_t *) &value_size,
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

/* Tests the libewf_handle_get_hash_value function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_get_hash_value(
     void )
{
	libcerror_error_t *error   = NULL;
	uint8_t value_string[ 32 ] = { 0 };
	int result                 = 0;

	/* Test error cases
	 */
	result = libewf_handle_get_hash_value(
	          NULL,
	          (uint8_t *) "MD5",
	          3,
	          value_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libewf_handle_set_hash_value function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_handle_set_hash_value(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_handle_set_hash_value(
	          NULL,
	          (uint8_t *) "MD5",
	          3,
	          (uint8_t *) "value",
	          5,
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

/* Tests the libewf_file_entry_get_amount_of_sub_file_entries function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_file_entry_get_amount_of_sub_file_entries(
     void )
{
	libcerror_error_t *error       = NULL;
	int amount_of_sub_file_entries = 0;
	int result                     = 0;

	/* Test error cases
	 */
	result = libewf_file_entry_get_amount_of_sub_file_entries(
	          NULL,
	          (int *) &amount_of_sub_file_entries,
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

/* Tests the libewf_file_entry_get_name_size function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_file_entry_get_name_size(
     void )
{
	libcerror_error_t *error = NULL;
	size_t name_size         = 0;
	int result               = 0;

	/* Test error cases
	 */
	result = libewf_file_entry_get_name_size(
	          NULL,
	          (size_t *) &name_size,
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

/* Tests the libewf_file_entry_get_name function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_legacy_file_entry_get_name(
     void )
{
	libcerror_error_t *error   = NULL;
	uint8_t value_string[ 16 ] = { 0 };
	int result                 = 0;

	/* Test error cases
	 */
	result = libewf_file_entry_get_name(
	          NULL,
	          value_string,
	          16,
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
	 "libewf_get_flags_read",
	 ewf_test_legacy_get_flags );
	EWF_TEST_RUN(
	 "libewf_handle_add_acquiry_error",
	 ewf_test_legacy_handle_add_acquiry_error );
	EWF_TEST_RUN(
	 "libewf_handle_add_session",
	 ewf_test_legacy_handle_add_session );
	EWF_TEST_RUN(
	 "libewf_handle_set_maximum_amount_of_open_handles",
	 ewf_test_legacy_handle_set_maximum_amount_of_open_handles );
	EWF_TEST_RUN(
	 "libewf_handle_add_crc_error",
	 ewf_test_legacy_handle_add_crc_error );
	EWF_TEST_RUN(
	 "libewf_handle_get_segment_file_size",
	 ewf_test_legacy_handle_get_segment_file_size );
	EWF_TEST_RUN(
	 "libewf_handle_set_segment_file_size",
	 ewf_test_legacy_handle_set_segment_file_size );
	EWF_TEST_RUN(
	 "libewf_handle_get_delta_segment_file_size",
	 ewf_test_legacy_handle_get_delta_segment_file_size );
	EWF_TEST_RUN(
	 "libewf_handle_set_delta_segment_file_size",
	 ewf_test_legacy_handle_set_delta_segment_file_size );
	EWF_TEST_RUN(
	 "libewf_handle_get_amount_of_sectors",
	 ewf_test_legacy_handle_get_amount_of_sectors );
	EWF_TEST_RUN(
	 "libewf_handle_get_write_amount_of_chunks",
	 ewf_test_legacy_handle_get_write_amount_of_chunks );
	EWF_TEST_RUN(
	 "libewf_handle_set_read_wipe_chunk_on_error",
	 ewf_test_legacy_handle_set_read_wipe_chunk_on_error );
	EWF_TEST_RUN(
	 "libewf_handle_get_amount_of_acquiry_errors",
	 ewf_test_legacy_handle_get_amount_of_acquiry_errors );
	EWF_TEST_RUN(
	 "libewf_handle_get_number_of_crc_errors",
	 ewf_test_legacy_handle_get_number_of_crc_errors );
	EWF_TEST_RUN(
	 "libewf_handle_get_amount_of_crc_errors",
	 ewf_test_legacy_handle_get_amount_of_crc_errors );
	EWF_TEST_RUN(
	 "libewf_handle_get_crc_error",
	 ewf_test_legacy_handle_get_crc_error );
	EWF_TEST_RUN(
	 "libewf_handle_get_amount_of_sessions",
	 ewf_test_legacy_handle_get_amount_of_sessions );
	EWF_TEST_RUN(
	 "libewf_handle_get_amount_of_header_values",
	 ewf_test_legacy_handle_get_amount_of_header_values );
	EWF_TEST_RUN(
	 "libewf_handle_get_header_value_size",
	 ewf_test_legacy_handle_get_header_value_size );
	EWF_TEST_RUN(
	 "libewf_handle_get_header_value",
	 ewf_test_legacy_handle_get_header_value );
	EWF_TEST_RUN(
	 "libewf_handle_set_header_value",
	 ewf_test_legacy_handle_set_header_value );
	EWF_TEST_RUN(
	 "libewf_handle_get_amount_of_hash_values",
	 ewf_test_legacy_handle_get_amount_of_hash_values );
	EWF_TEST_RUN(
	 "libewf_handle_get_hash_value_size",
	 ewf_test_legacy_handle_get_hash_value_size );
	EWF_TEST_RUN(
	 "libewf_handle_get_hash_value",
	 ewf_test_legacy_handle_get_hash_value );
	EWF_TEST_RUN(
	 "libewf_handle_set_hash_value",
	 ewf_test_legacy_handle_set_hash_value );
	EWF_TEST_RUN(
	 "libewf_file_entry_get_amount_of_sub_file_entries",
	 ewf_test_legacy_file_entry_get_amount_of_sub_file_entries );
	EWF_TEST_RUN(
	 "libewf_file_entry_get_name_size",
	 ewf_test_legacy_file_entry_get_name_size );
	EWF_TEST_RUN(
	 "libewf_file_entry_get_name",
	 ewf_test_legacy_file_entry_get_name );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
