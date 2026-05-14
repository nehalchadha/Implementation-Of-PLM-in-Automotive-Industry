/*
 * ============================================================================
 * FILE        : part_number_validator.cpp
 * DESCRIPTION : Custom Teamcenter ITK Exit Handler — Part Number Convention
 *               Validator for automotive PLM deployments.
 *
 *               This handler intercepts the ITEM_create_item operation and
 *               validates the proposed item ID against a configurable
 *               automotive part-numbering convention BEFORE the item is
 *               committed to the Teamcenter database.
 *
 * USE CASE    : Enforcing data quality governance policies across large
 *               multi-user PLM deployments in automotive environments.
 *               Prevents non-conformant part numbers from ever entering
 *               the PLM system, eliminating downstream data cleanup costs.
 *
 * PART NUMBER FORMAT ENFORCED:
 *               2 uppercase letters (commodity prefix) + 6 digits
 *               Example valid IDs: EN000123, TR456789, MB001001
 *               Regex pattern: ^[A-Z]{2}[0-9]{6}$
 *
 * HOW IT WORKS:
 *   1. USER_exit_init()              — called at module load; registers this
 *                                      handler as METHOD_BEFORE_ACTION against
 *                                      the ITEM_create_item ITK exit point.
 *
 *   2. USER_item_create_validate()   — the actual callback; runs before
 *                                      Teamcenter's core item creation logic.
 *      a. Extracts proposed item_id from va_list args
 *      b. Compiles POSIX extended regex: PART_NUM_PATTERN
 *      c. Executes regexec() to test the item_id
 *      d. If match fails:
 *           - EMH_store_error_s1() deposits a structured error record on the
 *             Teamcenter error stack (shown to user as validation failure)
 *           - Returns CUSTOM_ERR_CODE to abort the create transaction
 *      e. If match passes: returns ITK_ok to allow creation to proceed
 *
 * KEY DESIGN DECISIONS:
 *   - Regex compile failure is treated as non-fatal (returns ITK_ok) to
 *     prevent a misconfigured validator from blocking all item creation.
 *   - regfree() is always called after regexec() to prevent memory leaks
 *     in long-running server processes.
 *   - METHOD_BEFORE_ACTION ensures the database is never touched if
 *     validation fails — no partial records, no rollback needed.
 *
 * EXTENSIBILITY:
 *   The pattern #define can be updated to enforce different naming rules
 *   per commodity type. The handler can also be extended to call external
 *   REST APIs for validation against a central part number registry.
 *
 * COMPILE     : Compile as a shared library (.so on Linux, .dll on Windows).
 *               Link against Teamcenter ITK and method libraries.
 *               Register the shared library in Teamcenter's USER_exits config.
 *
 * AUTHOR      : Nehal Chadha, Saanvi Bhat
 * INSTITUTION : Chitkara University — Dept. of Computer Science & Engineering
 * REFERENCE   : Siemens Teamcenter ITK Programmer's Guide
 * ============================================================================
 */

#include "Header.h"
#include <tccore/aom.h>
#include <tccore/item.h>
#include <tc/emh.h>
#include <string.h>
#include <regex.h>


/* ============================================================================
 * CONSTANTS
 * ============================================================================ */

/**
 * PART_NUM_PATTERN
 * POSIX extended regular expression for automotive part number validation.
 *
 * Breakdown:
 *   ^         — start of string (no leading characters allowed)
 *   [A-Z]{2}  — exactly 2 uppercase ASCII letters (commodity type prefix)
 *   [0-9]{6}  — exactly 6 decimal digits (sequential part number)
 *   $         — end of string (no trailing characters allowed)
 *
 * Valid examples  : EN000123, TR456789, MB001001
 * Invalid examples: en000123 (lowercase), EN12345 (5 digits), EN0001234 (7 digits)
 *
 * To adapt for a different convention, update this pattern only — the
 * validation logic below requires no changes.
 */
#define PART_NUM_PATTERN  "^[A-Z]{2}[0-9]{6}$"

/**
 * CUSTOM_ERR_CODE
 * Organisation-specific Teamcenter error code returned when validation fails.
 * Must be in the range allocated to your site's custom error codes.
 * Register a corresponding message in the Teamcenter error message file.
 */
#define CUSTOM_ERR_CODE   700001


/* ============================================================================
 * VALIDATION CALLBACK
 * ============================================================================ */

/**
 * USER_item_create_validate
 *
 * ITK exit handler invoked before every ITEM_create_item call.
 * Validates the proposed item ID against PART_NUM_PATTERN.
 *
 * @param msg   Teamcenter method message descriptor (not used here)
 * @param args  Variable argument list; first argument is the proposed item ID
 * @return      ITK_ok if validation passes, CUSTOM_ERR_CODE if it fails
 */
int USER_item_create_validate(METHOD_message_t* msg, va_list args)
{
    char*   item_id  = va_arg(args, char*);   /* Proposed item identifier    */
    int     ifail    = ITK_ok;                 /* Return status               */
    regex_t regex;                             /* Compiled regex object       */
    int     reti;                              /* Regex function return value */

    /* ---------------------------------------------------------------------- */
    /* Step 1: Compile the part-number regex pattern                          */
    /* ---------------------------------------------------------------------- */
    reti = regcomp(&regex, PART_NUM_PATTERN, REG_EXTENDED | REG_NOSUB);

    if (reti != 0)
    {
        /*
         * Regex compilation failure is non-fatal.
         * Log the issue but allow item creation to proceed, so a
         * misconfigured validator doesn't block all users.
         */
        printf("\n\t[Validator] Failed to compile regex pattern.");
        return ITK_ok;
    }

    /* ---------------------------------------------------------------------- */
    /* Step 2: Execute the pattern match against the proposed item ID         */
    /* ---------------------------------------------------------------------- */
    reti = regexec(&regex, item_id, 0, NULL, 0);
    regfree(&regex);   /* Always free compiled regex to prevent memory leaks  */

    /* ---------------------------------------------------------------------- */
    /* Step 3: Handle the result                                               */
    /* ---------------------------------------------------------------------- */
    if (reti != 0)
    {
        /*
         * Part number does NOT conform to the naming convention.
         *
         * EMH_store_error_s1() deposits a structured error record onto the
         * Teamcenter error stack. The Teamcenter client (rich client or web)
         * surfaces this to the user as a descriptive validation failure dialog,
         * preventing the save operation from completing.
         */
        EMH_store_error_s1(EMH_severity_error,
                           CUSTOM_ERR_CODE,
                           item_id);

        printf("\n\t[Validator] REJECTED: '%s' violates naming convention.", item_id);
        printf("\n\t           Expected format: 2 uppercase letters + 6 digits.");

        ifail = CUSTOM_ERR_CODE;  /* Non-zero: abort the create transaction   */
    }
    else
    {
        /* Part number conforms — allow creation to proceed */
        printf("\n\t[Validator] Part number '%s' passed validation.", item_id);
    }

    return ifail;
}


/* ============================================================================
 * EXIT HANDLER REGISTRATION
 * ============================================================================ */

/**
 * USER_exit_init
 *
 * Called automatically by Teamcenter when this shared library is loaded.
 * Registers USER_item_create_validate as a METHOD_BEFORE_ACTION callback
 * against the ITEM_create_item operation.
 *
 * METHOD_BEFORE_ACTION means the validator runs BEFORE Teamcenter's core
 * item creation logic — so if validation fails, the database is never touched.
 *
 * @return  ITK_ok on successful registration, error code otherwise
 */
int USER_exit_init(void)
{
    return METHOD_add_method(
               "ITEM_create_item",          /* ITK operation to intercept    */
               USER_item_create_validate,   /* Our callback function         */
               NULL,                        /* No cleanup (post-action) hook */
               METHOD_BEFORE_ACTION);       /* Run before core logic         */
}
