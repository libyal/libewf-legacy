/*
 * Library single_file_tree type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "ewf_test_libcdata.h"
#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_macros.h"
#include "ewf_test_unused.h"

#include "../libewf/libewf_single_file_entry.h"
#include "../libewf/libewf_single_file_tree.h"

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests the libewf_single_file_tree_get_sub_node_by_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_single_file_tree_get_sub_node_by_utf8_name(
     void )
{
	uint8_t *file1_name                                  = NULL;
	uint8_t *file2_name                                  = NULL;
	uint8_t *parent_name                                 = NULL;

	libcerror_error_t *error                             = NULL;
	libcdata_tree_node_t *file1_node                     = NULL;
	libcdata_tree_node_t *file2_node                     = NULL;
	libcdata_tree_node_t *parent_node                    = NULL;
	libcdata_tree_node_t *sub_node                       = NULL;
	libewf_single_file_entry_t *file1_single_file_entry  = NULL;
	libewf_single_file_entry_t *file2_single_file_entry  = NULL;
	libewf_single_file_entry_t *parent_single_file_entry = NULL;
	libewf_single_file_entry_t *sub_single_file_entry    = NULL;
	int result                                           = 0;

	/* Build the single file tree for test
	 */
	file1_name = memory_allocate(
	              sizeof( uint8_t ) * 6 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file1_name",
	 file1_name );

	if( memory_copy(
	     file1_name,
	     "file1",
	     6 ) == NULL )
	{
		goto on_error;
	}
	file2_name = memory_allocate(
	              sizeof( uint8_t ) * 6 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file2_name",
	 file2_name );

	if( memory_copy(
	     file2_name,
	     "file2",
	     6 ) == NULL )
	{
		goto on_error;
	}
	parent_name = memory_allocate(
	               sizeof( uint8_t ) * 7 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "parent_name",
	 parent_name );

	if( memory_copy(
	     parent_name,
	     "parent",
	     7 ) == NULL )
	{
		goto on_error;
	}

	result = libcdata_tree_node_initialize(
	          &parent_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "parent_node",
	 parent_node );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_single_file_entry_initialize(
	          &parent_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "parent_single_file_entry",
	 parent_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_single_file_entry->name      = parent_name;
	parent_single_file_entry->name_size = 7;

	result = libcdata_tree_node_set_value(
	          parent_node,
	          (intptr_t *) parent_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_single_file_entry = NULL;

	result = libcdata_tree_node_initialize(
	          &file1_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file1_node",
	 file1_node );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_single_file_entry_initialize(
	          &file1_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file1_single_file_entry",
	 file1_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file1_single_file_entry->name      = file1_name;
	file1_single_file_entry->name_size = 6;

	result = libcdata_tree_node_set_value(
	          file1_node,
	          (intptr_t *) file1_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file1_single_file_entry = NULL;

	result = libcdata_tree_node_append_node(
	          parent_node,
	          file1_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file1_node = NULL;

	result = libcdata_tree_node_initialize(
	          &file2_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file2_node",
	 file2_node );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_single_file_entry_initialize(
	          &file2_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file2_single_file_entry",
	 file2_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file2_single_file_entry->name      = file2_name;
	file2_single_file_entry->name_size = 6;

	result = libcdata_tree_node_set_value(
	          file2_node,
	          (intptr_t *) file2_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file2_single_file_entry = NULL;

	result = libcdata_tree_node_append_node(
	          parent_node,
	          file2_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file2_node = NULL;

	/* Test regular cases
	 */
	result = libewf_single_file_tree_get_sub_node_by_utf8_name(
	          parent_node,
	          file1_name,
	          5,
	          &sub_node,
	          &sub_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_node",
	 sub_node );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_single_file_entry",
	 sub_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "name",
	 ( memory_compare(
	    sub_single_file_entry->name,
	    file1_name,
	    5 ) == 0 ? 1 : 0 ),
	 1 );

	result = libewf_single_file_tree_get_sub_node_by_utf8_name(
	          parent_node,
	          file2_name,
	          5,
	          &sub_node,
	          &sub_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_node",
	 sub_node );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_single_file_entry",
	 sub_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "name",
	 ( memory_compare(
	    sub_single_file_entry->name,
	    file2_name,
	    5 ) == 0 ? 1 : 0 ),
	 1 );

	/* Test value not present
	 */
	result = libewf_single_file_tree_get_sub_node_by_utf8_name(
	          parent_node,
	          (uint8_t *) "file3",
	          5,
	          &sub_node,
	          &sub_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "sub_node",
	 sub_node );

	EWF_TEST_ASSERT_IS_NULL(
	 "sub_single_file_entry",
	 sub_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_single_file_tree_get_sub_node_by_utf8_name(
	          NULL,
	          file1_name,
	          5,
	          &sub_node,
	          &sub_single_file_entry,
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

	result = libewf_single_file_tree_get_sub_node_by_utf8_name(
	          parent_node,
	          file1_name,
	          5,
	          NULL,
	          &sub_single_file_entry,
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

	result = libewf_single_file_tree_get_sub_node_by_utf8_name(
	          parent_node,
	          file1_name,
	          5,
	          &sub_node,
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

	/* Clean up
	 */
	result = libcdata_tree_node_free(
	          &parent_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libewf_single_file_entry_free,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "parent_node",
	 parent_node );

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
	if( parent_node != NULL )
	{
		libcdata_tree_node_free(
		 &parent_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_single_file_entry_free,
		 NULL );
	}
	if( file1_node != NULL )
	{
		libcdata_tree_node_free(
		 &file1_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_single_file_entry_free,
		 NULL );
	}
	if( file2_node != NULL )
	{
		libcdata_tree_node_free(
		 &file2_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_single_file_entry_free,
		 NULL );
	}
	if( parent_single_file_entry != NULL )
	{
		libewf_single_file_entry_free(
		 &parent_single_file_entry,
		 NULL );
	}
	if( file1_single_file_entry != NULL )
	{
		libewf_single_file_entry_free(
		 &file1_single_file_entry,
		 NULL );
	}
	if( file2_single_file_entry != NULL )
	{
		libewf_single_file_entry_free(
		 &file2_single_file_entry,
		 NULL );
	}
	if( parent_name != NULL )
	{
		memory_free(
		 parent_name );
	}
	if( file1_name != NULL )
	{
		memory_free(
		 file1_name );
	}
	if( file2_name != NULL )
	{
		memory_free(
		 file2_name );
	}
	return( 0 );
}

/* Tests the libewf_single_file_tree_get_sub_node_by_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_single_file_tree_get_sub_node_by_utf16_name(
     void )
{
	uint8_t *file1_utf8_name       = NULL;
	uint8_t *file2_utf8_name       = NULL;
	uint8_t *parent_name           = NULL;
	uint16_t file1_utf16_name[ 6 ] = {
		'f', 'i', 'l', 'e', '1', 0 };
	uint16_t file2_utf16_name[ 6 ] = {
		'f', 'i', 'l', 'e', '2', 0 };
	uint16_t file3_utf16_name[ 6 ] = {
		'f', 'i', 'l', 'e', '3', 0 };

	libcerror_error_t *error                     = NULL;
	libcdata_tree_node_t *file1_node              = NULL;
	libcdata_tree_node_t *file2_node              = NULL;
	libcdata_tree_node_t *parent_node             = NULL;
	libcdata_tree_node_t *sub_node                = NULL;
	libewf_single_file_entry_t *file1_single_file_entry = NULL;
	libewf_single_file_entry_t *file2_single_file_entry = NULL;
	libewf_single_file_entry_t *parent_single_file_entry = NULL;
	libewf_single_file_entry_t *sub_single_file_entry   = NULL;
	int result                                      = 0;

	/* Build the single file tree for test
	 */
	file1_utf8_name = memory_allocate(
	                   sizeof( uint8_t ) * 6 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file1_utf8_name",
	 file1_utf8_name );

	if( memory_copy(
	     file1_utf8_name,
	     "file1",
	     6 ) == NULL )
	{
		goto on_error;
	}
	file2_utf8_name = memory_allocate(
	                   sizeof( uint8_t ) * 6 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file2_utf8_name",
	 file2_utf8_name );

	if( memory_copy(
	     file2_utf8_name,
	     "file2",
	     6 ) == NULL )
	{
		goto on_error;
	}
	parent_name = memory_allocate(
	               sizeof( uint8_t ) * 7 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "parent_name",
	 parent_name );

	if( memory_copy(
	     parent_name,
	     "parent",
	     7 ) == NULL )
	{
		goto on_error;
	}

	result = libcdata_tree_node_initialize(
	          &parent_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "parent_node",
	 parent_node );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_single_file_entry_initialize(
	          &parent_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "parent_single_file_entry",
	 parent_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_single_file_entry->name      = parent_name;
	parent_single_file_entry->name_size = 7;

	result = libcdata_tree_node_set_value(
	          parent_node,
	          (intptr_t *) parent_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	parent_single_file_entry = NULL;

	result = libcdata_tree_node_initialize(
	          &file1_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file1_node",
	 file1_node );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_single_file_entry_initialize(
	          &file1_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file1_single_file_entry",
	 file1_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file1_single_file_entry->name      = file1_utf8_name;
	file1_single_file_entry->name_size = 6;

	result = libcdata_tree_node_set_value(
	          file1_node,
	          (intptr_t *) file1_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file1_single_file_entry = NULL;

	result = libcdata_tree_node_append_node(
	          parent_node,
	          file1_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file1_node = NULL;

	result = libcdata_tree_node_initialize(
	          &file2_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file2_node",
	 file2_node );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_single_file_entry_initialize(
	          &file2_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "file2_single_file_entry",
	 file2_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file2_single_file_entry->name      = file2_utf8_name;
	file2_single_file_entry->name_size = 6;

	result = libcdata_tree_node_set_value(
	          file2_node,
	          (intptr_t *) file2_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file2_single_file_entry = NULL;

	result = libcdata_tree_node_append_node(
	          parent_node,
	          file2_node,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file2_node = NULL;

	/* Test regular cases
	 */
	result = libewf_single_file_tree_get_sub_node_by_utf16_name(
	          parent_node,
	          file1_utf16_name,
	          5,
	          &sub_node,
	          &sub_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_node",
	 sub_node );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_single_file_entry",
	 sub_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "name",
	 ( memory_compare(
	    sub_single_file_entry->name,
	    file1_utf8_name,
	    5 ) == 0 ? 1 : 0 ),
	 1 );

	result = libewf_single_file_tree_get_sub_node_by_utf16_name(
	          parent_node,
	          file2_utf16_name,
	          5,
	          &sub_node,
	          &sub_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_node",
	 sub_node );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_single_file_entry",
	 sub_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "name",
	 ( memory_compare(
	    sub_single_file_entry->name,
	    file2_utf8_name,
	    5 ) == 0 ? 1 : 0 ),
	 1 );

	/* Test value not present
	 */
	result = libewf_single_file_tree_get_sub_node_by_utf16_name(
	          parent_node,
	          file3_utf16_name,
	          5,
	          &sub_node,
	          &sub_single_file_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "sub_node",
	 sub_node );

	EWF_TEST_ASSERT_IS_NULL(
	 "sub_single_file_entry",
	 sub_single_file_entry );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_single_file_tree_get_sub_node_by_utf16_name(
	          NULL,
	          file1_utf16_name,
	          5,
	          &sub_node,
	          &sub_single_file_entry,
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

	result = libewf_single_file_tree_get_sub_node_by_utf16_name(
	          parent_node,
	          file1_utf16_name,
	          5,
	          NULL,
	          &sub_single_file_entry,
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

	result = libewf_single_file_tree_get_sub_node_by_utf16_name(
	          parent_node,
	          file1_utf16_name,
	          5,
	          &sub_node,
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

	/* Clean up
	 */
	result = libcdata_tree_node_free(
	          &parent_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libewf_single_file_entry_free,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "parent_node",
	 parent_node );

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
	if( parent_node != NULL )
	{
		libcdata_tree_node_free(
		 &parent_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_single_file_entry_free,
		 NULL );
	}
	if( file1_node != NULL )
	{
		libcdata_tree_node_free(
		 &file1_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_single_file_entry_free,
		 NULL );
	}
	if( file2_node != NULL )
	{
		libcdata_tree_node_free(
		 &file2_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libewf_single_file_entry_free,
		 NULL );
	}
	if( parent_single_file_entry != NULL )
	{
		libewf_single_file_entry_free(
		 &parent_single_file_entry,
		 NULL );
	}
	if( file1_single_file_entry != NULL )
	{
		libewf_single_file_entry_free(
		 &file1_single_file_entry,
		 NULL );
	}
	if( file2_single_file_entry != NULL )
	{
		libewf_single_file_entry_free(
		 &file2_single_file_entry,
		 NULL );
	}
	if( parent_name != NULL )
	{
		memory_free(
		 parent_name );
	}
	if( file1_utf8_name != NULL )
	{
		memory_free(
		 file1_utf8_name );
	}
	if( file2_utf8_name != NULL )
	{
		memory_free(
		 file2_utf8_name );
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
	 "libewf_single_file_tree_get_sub_node_by_utf8_name",
	 ewf_test_single_file_tree_get_sub_node_by_utf8_name );

	EWF_TEST_RUN(
	 "libewf_single_file_tree_get_sub_node_by_utf16_name",
	 ewf_test_single_file_tree_get_sub_node_by_utf16_name );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
