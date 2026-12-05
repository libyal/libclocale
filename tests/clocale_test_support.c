/*
 * Library support functions test program
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#define __USE_GNU
#include <dlfcn.h>
#undef __USE_GNU
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "clocale_test_libcerror.h"
#include "clocale_test_libclocale.h"
#include "clocale_test_macros.h"
#include "clocale_test_unused.h"

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ ) && !defined( LIBCLOCALE_DLL_IMPORT )
#define HAVE_CLOCALE_TEST_FUNCTION_HOOK	1
#endif

#if defined( HAVE_CLOCALE_TEST_FUNCTION_HOOK ) && defined( HAVE_BINDTEXTDOMAIN ) && defined( HAVE_TEXTDOMAIN ) && defined( LOCALEDIR )

#if defined( HAVE_LIBINTL_H ) && defined( ENABLE_NLS )
#include <libintl.h>
#endif

static char *(*clocale_test_real_bindtextdomain)(const char *, const char *) = NULL;
static char *(*clocale_test_real_textdomain)(const char *)                   = NULL;

int clocale_test_bindtextdomain_attempts_before_fail                         = -1;
int clocale_test_textdomain_attempts_before_fail                             = -1;

/* Custom bindtextdomain for testing error cases
 * Returns the directory name if successful or NULL otherwise
 */
char *bindtextdomain(
       const char *domainname,
       const char *dirname )
{
	char *result = NULL;

	if( clocale_test_real_bindtextdomain == NULL )
	{
		clocale_test_real_bindtextdomain = dlsym(
		                                    RTLD_NEXT,
		                                    "bindtextdomain" );
	}
	if( clocale_test_bindtextdomain_attempts_before_fail == 0 )
	{
		clocale_test_bindtextdomain_attempts_before_fail = -1;

		return( NULL );
	}
	else if( clocale_test_bindtextdomain_attempts_before_fail > 0 )
	{
		clocale_test_bindtextdomain_attempts_before_fail--;
	}
	result = clocale_test_real_bindtextdomain(
	          domainname,
	          dirname );

	return( result );
}

/* Custom textdomain for testing error cases
 * Returns the domain name if successful or NULL otherwise
 */
char *textdomain(
       const char *domainname )
{
	char *result = NULL;

	if( clocale_test_real_textdomain == NULL )
	{
		clocale_test_real_textdomain = dlsym(
		                                RTLD_NEXT,
		                                "textdomain" );
	}
	if( clocale_test_textdomain_attempts_before_fail == 0 )
	{
		clocale_test_textdomain_attempts_before_fail = -1;

		return( NULL );
	}
	else if( clocale_test_textdomain_attempts_before_fail > 0 )
	{
		clocale_test_textdomain_attempts_before_fail--;
	}
	result = clocale_test_real_textdomain(
	          domainname );

	return( result );
}

#endif /* defined( HAVE_CLOCALE_TEST_FUNCTION_HOOK ) && defined( HAVE_BINDTEXTDOMAIN ) && defined( HAVE_TEXTDOMAIN ) && defined( LOCALEDIR ) */

/* Tests the libclocale_get_version function
 * Returns 1 if successful or 0 if not
 */
int clocale_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	/* Test regular cases
	 */
	version_string = libclocale_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBCLOCALE_VERSION_STRING,
	          9 );

	CLOCALE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libclocale_initialize function
 * Returns 1 if successful or 0 if not
 */
int clocale_test_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = -1;
	int result               = 0;

	/* Test regular cases
	 */
	result = libclocale_initialize(
	          "test",
	          &error );

	CLOCALE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CLOCALE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libclocale_codepage_get(
	          &codepage,
	          &error );

	CLOCALE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CLOCALE_TEST_ASSERT_NOT_EQUAL_INT(
	 "codepage",
	 codepage,
	 -1 );

	CLOCALE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libclocale_initialize(
	          NULL,
	          &error );

	CLOCALE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CLOCALE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CLOCALE_TEST_FUNCTION_HOOK ) && defined( HAVE_BINDTEXTDOMAIN ) && defined( HAVE_TEXTDOMAIN ) && defined( LOCALEDIR )

	/* Test libclocale_initialize with bindtextdomain failing
	 */
	clocale_test_bindtextdomain_attempts_before_fail = 0;

	result = libclocale_initialize(
	          "test",
	          &error );

	if( clocale_test_bindtextdomain_attempts_before_fail != -1 )
	{
		clocale_test_bindtextdomain_attempts_before_fail = -1;
	}
	else
	{
		CLOCALE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CLOCALE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libclocale_initialize with textdomain failing
	 */
	clocale_test_textdomain_attempts_before_fail = 0;

	result = libclocale_initialize(
	          "test",
	          &error );

	if( clocale_test_textdomain_attempts_before_fail != -1 )
	{
		clocale_test_textdomain_attempts_before_fail = -1;
	}
	else
	{
		CLOCALE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CLOCALE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CLOCALE_TEST_FUNCTION_HOOK ) && defined( HAVE_BINDTEXTDOMAIN ) && defined( HAVE_TEXTDOMAIN ) && defined( LOCALEDIR ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc CLOCALE_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] CLOCALE_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc CLOCALE_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] CLOCALE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	CLOCALE_TEST_UNREFERENCED_PARAMETER( argc )
	CLOCALE_TEST_UNREFERENCED_PARAMETER( argv )

	CLOCALE_TEST_RUN(
	 "libclocale_get_version",
	 clocale_test_get_version );

	CLOCALE_TEST_RUN(
	 "libclocale_initialize",
	 clocale_test_initialize );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

