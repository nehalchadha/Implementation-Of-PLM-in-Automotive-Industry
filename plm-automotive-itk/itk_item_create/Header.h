/*
 * ============================================================================
 * FILE        : Header.h
 * DESCRIPTION : Placeholder header for ITK Item Create utility.
 *
 *               In a real Teamcenter ITK build environment, this file would
 *               include the standard Teamcenter ITK headers required for the
 *               specific functions used in item_create.c. Replace this with
 *               your actual Teamcenter SDK include path configuration.
 *
 * TYPICAL ITK INCLUDES NEEDED FOR item_create.c:
 *
 *   #include <tccore/item.h>          // ITEM_create_item, ITEM_save_item
 *   #include <sa/sa.h>                // SA_find_user2, SA_ask_user_home_folder
 *   #include <fclasses/tc_string.h>   // String utilities
 *   #include <tccore/aom.h>           // AOM_save_with_extensions
 *   #include <folder/fl.h>            // FL_insert
 *   #include <tc/emh.h>              // EMH_ask_error_text, ITK_ok
 *   #include <tc/tc_startup.h>        // ITK session management
 *   #include <stdio.h>
 *
 * NOTE: Actual header paths depend on your Teamcenter installation directory
 *       and version. Set TC_ROOT and include paths in your Makefile or
 *       build system accordingly.
 *
 * AUTHOR      : Nehal Chadha, Saanvi Bhat
 * INSTITUTION : Chitkara University — Dept. of Computer Science & Engineering
 * ============================================================================
 */

#ifndef HEADER_H
#define HEADER_H

/* --- Standard C headers --- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Replace the block below with your actual Teamcenter ITK SDK includes.
 * Example (adjust TC_ROOT to your installation path):
 *
 *   #include <tccore/item.h>
 *   #include <tccore/aom.h>
 *   #include <sa/sa.h>
 *   #include <folder/fl.h>
 *   #include <tc/emh.h>
 *   #include <tc/tc_startup.h>
 */

/* Teamcenter ITK type definitions (provided by Teamcenter SDK) */
typedef unsigned int tag_t;    /* Teamcenter object handle */
#define ITK_ok  0              /* Success return code      */

/* Forward declarations — implemented by Teamcenter ITK libraries */
extern int ITEM_create_item(const char* id, const char* name,
                             const char* type, const char* rev_id,
                             tag_t* item, tag_t* rev);
extern int ITEM_save_item(tag_t item);
extern int SA_find_user2(const char* username, tag_t* user);
extern int SA_ask_user_home_folder(tag_t user, tag_t* folder);
extern int FL_insert(tag_t folder, tag_t object, int position);
extern int AOM_save_with_extensions(tag_t object);
extern void EMH_ask_error_text(int ifail, char** text);

#endif /* HEADER_H */
