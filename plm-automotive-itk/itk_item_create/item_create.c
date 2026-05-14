/*
 * ============================================================================
 * FILE        : item_create.c
 * DESCRIPTION : ITK (Integration Toolkit) batch utility for Siemens Teamcenter.
 *               Creates a new Teamcenter Item with a given ID and name, then
 *               inserts it into the authenticated user's Home folder.
 *
 * USE CASE    : Automotive PLM deployments where thousands of part items must
 *               be created programmatically from engineering release lists or
 *               legacy system exports — without going through the Teamcenter
 *               rich client one record at a time.
 *
 * HOW IT WORKS:
 *   1. ITEM_create_item()         — instantiates a new Item + Revision A in memory
 *   2. ITEM_save_item()           — persists the Item to the Teamcenter database
 *   3. SA_find_user2()            — resolves the authenticated user's tag_t handle
 *   4. SA_ask_user_home_folder()  — fetches that user's Home folder tag_t
 *   5. FL_insert()                — inserts the new Item into the Home folder
 *   6. AOM_save_with_extensions() — commits the folder update, including any
 *                                   registered extension hook processing
 *
 * ARGUMENTS   :
 *   -id    <item_id>    Unique item identifier (e.g., EN000123)
 *   -name  <item_name>  Human-readable item name
 *   -u     <username>   Authenticated Teamcenter username
 *
 * ERROR HANDLING:
 *   All ITK calls return an integer status code. Non-zero means failure.
 *   EMH_ask_error_text() translates Teamcenter error codes into readable
 *   messages for diagnostic traceability in production batch environments.
 *
 * COMPILE     : Link against Teamcenter ITK libraries.
 *               Refer to Teamcenter ITK Function Reference for library list.
 *
 * AUTHOR      : Nehal Chadha, Saanvi Bhat
 * INSTITUTION : Chitkara University — Dept. of Computer Science & Engineering
 * REFERENCE   : Siemens Teamcenter ITK Programmer's Guide
 * ============================================================================
 */

#include "Header.h"


int Item_create(char* id, char* name, char* u)
{
    int   ifail1;
    char* error1;
    tag_t item, rev, user, Home;

    /* ------------------------------------------------------------------ */
    /* Step 1: Create the Item and its initial Revision A in Teamcenter    */
    /* ------------------------------------------------------------------ */
    ifail1 = ITEM_create_item(id, name, "Item", "A", &item, &rev);

    if (ifail1 == ITK_ok)
        printf("\n\t*** Item created successfully ***");
    else {
        EMH_ask_error_text(ifail1, &error1);
        printf("\n\t%s", error1);
    }

    /* ------------------------------------------------------------------ */
    /* Step 2: Persist the Item to the database                            */
    /* ------------------------------------------------------------------ */
    ifail1 = ITEM_save_item(item);

    /* ------------------------------------------------------------------ */
    /* Step 3: Resolve user and their Home folder                          */
    /* ------------------------------------------------------------------ */
    ifail1 = SA_find_user2(u, &user);
    ifail1 = SA_ask_user_home_folder(user, &Home);

    /* ------------------------------------------------------------------ */
    /* Step 4: Insert the new Item into the user's Home folder             */
    /* ------------------------------------------------------------------ */
    ifail1 = FL_insert(Home, item, 999);

    if (ifail1 == ITK_ok)
        printf("\n\t*** Item inserted to Home folder successfully ***");
    else {
        EMH_ask_error_text(ifail1, &error1);
        printf("\n\t%s", error1);
    }

    /* ------------------------------------------------------------------ */
    /* Step 5: Commit the folder state with extension hook processing      */
    /* ------------------------------------------------------------------ */
    ifail1 = AOM_save_with_extensions(Home);

    if (ifail1 == ITK_ok)
        printf("\n\t*** Item saved to Home folder successfully ***");

    return 0;
}
