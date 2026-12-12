/*
 * OSS-Fuzz target for libhibr file type
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libhibr.h"
#include "ossfuzz_libbfio.h"

#if !defined( LIBHIBR_HAVE_BFIO )

/* Opens a file using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBHIBR_EXTERN \
int libhibr_file_open_file_io_handle(
     libhibr_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libhibr_error_t **error );

#endif /* !defined( LIBHIBR_HAVE_BFIO ) */

int LLVMFuzzerTestOneInput(
      const uint8_t *data,
      size_t size )
{
	uint8_t buffer[ 512 ];
	libbfio_handle_t *file_io_handle = NULL;
	libhibr_file_t *file             = NULL;
	off64_t media_offset              = 0;
	size64_t media_size               = 0;
	off64_t value_offset              = 0;
	int read_iterator                 = 0;

	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libhibr_file_initialize(
	     &file,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libhibr_file_open_file_io_handle(
	     file,
	     file_io_handle,
	     LIBHIBR_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libhibr;
	}
	if( libhibr_file_get_media_size(
	     file,
	     &media_size,
	     NULL ) == 1 )
	{
		/* Read the (media) data, which decompresses the compressed page
		 * data on demand
		 */
		for( read_iterator = 0;
		     read_iterator < 128;
		     read_iterator++ )
		{
			if( media_offset >= media_size )
			{
				break;
			}
			if( libhibr_file_read_buffer_at_offset(
			     file,
			     buffer,
			     sizeof( buffer ),
			     media_offset,
			     NULL ) == -1 )
			{
				goto on_error_libhibr;
			}
			media_offset += 497;
		}
	}
	if( libhibr_file_read_buffer(
	     file,
	     buffer,
	     sizeof( buffer ),
	     NULL ) == -1 )
	{
		goto on_error_libhibr;
	}
	libhibr_file_seek_offset(
	      file,
	      0,
	      SEEK_SET,
	      NULL );
	libhibr_file_get_offset(
	      file,
	      &value_offset,
	      NULL );

	libhibr_file_close(
	 file,
	 NULL );

on_error_libhibr:
	libhibr_file_free(
	 &file,
	 NULL );

on_error_libbfio:
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	return( 0 );
}

} /* extern "C" */
