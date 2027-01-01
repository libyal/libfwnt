/*
 * The internal extern definition
 *
 * Copyright (C) 2009-2027, Joachim Metz <joachim.metz@gmail.com>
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

#if !defined( _LIBFWNT_INTERNAL_EXTERN_H )
#define _LIBFWNT_INTERNAL_EXTERN_H

#include <common.h>

#if !defined( __CYGWIN__ ) && !defined( _WIN32 ) && defined( __has_attribute )
#if __has_attribute( visibility )
#define LIBFWNT_INTERNAL			__attribute__((visibility("hidden"))) extern

#else
#define LIBFWNT_INTERNAL			extern

#endif /* __has_attribute( visibility ) */
#else
#define LIBFWNT_INTERNAL			extern

#endif /* !defined( __CYGWIN__ ) && !defined( _WIN32 ) && defined( __has_attribute ) */

/* Define HAVE_LOCAL_LIBFWNT for local use of libfwnt
 */
#if !defined( HAVE_LOCAL_LIBFWNT )

#include <libfwnt/extern.h>

#else
#define LIBFWNT_EXTERN			/* extern */
#define LIBFWNT_EXTERN_VARIABLE		LIBFWNT_INTERNAL

#endif /* !defined( HAVE_LOCAL_LIBFWNT ) */

#if defined( __clang__ ) && defined( __has_attribute )
#if __has_attribute( ownership_holds )
#define LIBFWNT_HOLDS_OWNERSHIP( index )	__attribute__((ownership_holds(malloc, index)))

#else
#define LIBFWNT_HOLDS_OWNERSHIP( index )

#endif /* __has_attribute( ownership_holds ) */
#else
#define LIBFWNT_HOLDS_OWNERSHIP( index )

#endif /* defined( __clang__ ) && defined( __has_attribute ) */

#endif /* !defined( _LIBFWNT_INTERNAL_EXTERN_H ) */

