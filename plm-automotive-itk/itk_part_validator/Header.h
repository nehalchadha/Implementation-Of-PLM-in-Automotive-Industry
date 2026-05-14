/*
 * ============================================================================
 * FILE        : Header.h
 * DESCRIPTION : Placeholder header for the ITK Part Number Validator.
 *
 *               In a real Teamcenter ITK build environment, this file is
 *               replaced by your site-specific include configuration that
 *               points to the Teamcenter SDK headers.
 *
 * TYPICAL ITK INCLUDES NEEDED FOR part_number_validator.cpp:
 *
 *   #include <tccore/aom.h>           // AOM object management
 *   #include <tccore/item.h>          // ITEM_create_item exit point
 *   #include <tc/emh.h>              // EMH_store_error_s1, EMH_severity_error
 *   #include <tc/method.h>           // METHOD_add_method, METHOD_BEFORE_ACTION
 *                                    // METHOD_message_t
 *   #include <tc/tc_startup.h>        // ITK_ok, session management
 *   #include <string.h>
 *   #include <regex.h>               // POSIX regex (regcomp, regexec, regfree)
 *
 * NOTE: Actual header paths depend on your Teamcenter installation directory
 *       and version. Set TC_ROOT and include paths in your Makefile or
 *       CMakeLists.txt accordingly.
 *
 * AUTHOR      : Nehal Chadha, Saanvi Bhat
 * INSTITUTION : Chitkara University — Dept. of Computer Science & Engineering
 * ============================================================================
 */

#ifndef HEADER_H
#define HEADER_H

/* --- Standard headers --- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <regex.h>

/*
 * Replace the block below with your actual Teamcenter ITK SDK includes.
 * Refer to your TC_ROOT/include directory for the full header tree.
 */

/* Teamcenter ITK type definitions (provided by Teamcenter SDK) */
typedef unsigned int tag_t;    /* Teamcenter object handle */
#define ITK_ok  0              /* Success return code      */

/* Teamcenter method framework types */
typedef struct METHOD_message_s METHOD_message_t;
#define METHOD_BEFORE_ACTION  1

/* EMH severity levels */
#define EMH_severity_error  3

/* Forward declarations — implemented by Teamcenter ITK libraries */
extern int METHOD_add_method(const char* operation,
                              int (*func)(METHOD_message_t*, va_list),
                              void* reserved,
                              int action_type);

extern void EMH_store_error_s1(int severity, int code, const char* arg1);

#endif /* HEADER_H */
