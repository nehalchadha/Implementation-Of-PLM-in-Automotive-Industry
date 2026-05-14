# PLM Automotive ITK Customisations
### Siemens Teamcenter — Integration Toolkit (ITK) Code Samples

> **Research Paper:** *Implementation of PLM in the Automotive Manufacturing Industry: A Digital Thread and Multi-Layered Architectural Approach*
> **Authors:** Nehal Chadha, Saanvi Bhat
> **Institution:** Chitkara University Institute of Engineering and Technology, Dept. of Computer Science & Engineering

---

## Overview

This repository contains ITK (Integration Toolkit) code samples developed as part of a research study on Product Lifecycle Management (PLM) implementation in the automotive manufacturing sector.

The ITK is a **C/C++ API** that Siemens Teamcenter exposes for server-side customisation. ITK programmes compile as native executables or shared libraries and run inside the Teamcenter server environment — under the same authentication and access control framework as the standard clients. This makes them the standard mechanism for automating high-volume data operations, enforcing data quality rules, and building custom integrations that cannot be handled through configuration alone.

These samples demonstrate two of the most practically important ITK customisation patterns in automotive PLM deployments.

---

## Repository Structure

```
plm-automotive-itk/
│
├── README.md                          ← You are here
│
├── itk_item_create/
│   ├── item_create.c                  ← Batch item creation utility (C)
│   └── Header.h                       ← Include configuration placeholder
│
└── itk_part_validator/
    ├── part_number_validator.cpp      ← Part number validation exit handler (C++)
    └── Header.h                       ← Include configuration placeholder
```

---

## Code Samples

---

### 1. `itk_item_create/item_create.c` — Batch Item Creation Utility

**Language:** C
**Type:** Standalone ITK executable

#### What it does
Creates a new Teamcenter Item with a specified ID and name, and places it in the authenticated user's Home folder. This is a foundational pattern for **batch data migration** in automotive PLM deployments, where thousands of part items must be created programmatically from engineering release lists or legacy system exports — without going through the Teamcenter rich client one record at a time.

#### Why it matters
In automotive programmes, a single vehicle platform can have 10,000–50,000 part numbers. When migrating from a legacy PDM system or onboarding a new supplier's data, creating each item manually is not feasible. This utility automates the process and can be scripted to run over CSV export files from legacy systems.

#### Key ITK functions used

| Function | Purpose |
|---|---|
| `ITEM_create_item()` | Instantiates a new Item + Revision A in memory |
| `ITEM_save_item()` | Persists the Item to the Teamcenter database |
| `SA_find_user2()` | Resolves the authenticated user's `tag_t` handle |
| `SA_ask_user_home_folder()` | Fetches the user's Home folder `tag_t` |
| `FL_insert()` | Inserts the Item into the folder |
| `AOM_save_with_extensions()` | Commits the folder state with extension hook processing |
| `EMH_ask_error_text()` | Translates ITK integer error codes into readable messages |

#### How to run
```bash
# Compile (adjust TC_ROOT to your Teamcenter installation)
gcc -o item_create item_create.c \
    -I$TC_ROOT/include \
    -L$TC_ROOT/lib \
    -lc_utils -litem -lsa -lfolder -laom -ltc

# Execute
./item_create -id EN000123 -name "Engine Mount Bracket" -u tcadmin
```

---

### 2. `itk_part_validator/part_number_validator.cpp` — Part Number Convention Validator

**Language:** C++
**Type:** ITK shared library (exit handler / METHOD_BEFORE_ACTION callback)

#### What it does
A custom Teamcenter **exit handler** that intercepts every `ITEM_create_item` call and validates the proposed item identifier against an automotive part-numbering convention **before** the item is committed to the database. If the ID does not conform, a structured error is deposited on the Teamcenter error stack, the creation is aborted, and the user sees a descriptive validation failure message.

The enforced format is:
```
^[A-Z]{2}[0-9]{6}$
```
— exactly **2 uppercase letters** (commodity type prefix) followed by **6 decimal digits**.

| Valid | Invalid |
|---|---|
| `EN000123` | `en000123` (lowercase) |
| `TR456789` | `EN12345` (only 5 digits) |
| `MB001001` | `123EN00` (wrong order) |

#### Why it matters
In large automotive PLM deployments with hundreds of engineers and suppliers entering data, non-conformant part numbers cause cascading problems: failed ERP integrations, broken BOM structures, and expensive data cleanup projects. A pre-save validation exit prevents the problem at the source — the part number never enters the system if it fails the check. This is the **shift-left** approach applied to data quality.

#### How it works — registration flow

```
Teamcenter server starts
        │
        ▼
USER_exit_init() called automatically
        │
        ▼
METHOD_add_method() registers validator
against ITEM_create_item (BEFORE_ACTION)
        │
        ▼
Engineer attempts to create a part
        │
        ▼
USER_item_create_validate() fires FIRST
        │
   ┌────┴────┐
   │         │
PASS        FAIL
   │         │
proceed    EMH_store_error_s1()
           return CUSTOM_ERR_CODE
           (database untouched)
```

#### Key ITK functions used

| Function | Purpose |
|---|---|
| `METHOD_add_method()` | Registers the callback against an ITK exit point |
| `va_arg()` | Extracts the proposed item ID from the method argument list |
| `regcomp()` / `regexec()` | POSIX regex compile and match |
| `regfree()` | Releases compiled regex memory (critical in server processes) |
| `EMH_store_error_s1()` | Deposits a structured error on the Teamcenter error stack |

#### How to build and deploy
```bash
# Compile as a shared library
g++ -shared -fPIC -o libPartValidator.so part_number_validator.cpp \
    -I$TC_ROOT/include \
    -L$TC_ROOT/lib \
    -lc_utils -litem -ltcmethod -laom -ltc

# Register in Teamcenter:
# Add libPartValidator.so to TC_DATA/sitePreferences USER_exits list
# and restart the Teamcenter server for changes to take effect.
```

#### Customising the pattern
To enforce a different naming convention, update only the `#define`:
```c
/* Current: 2 letters + 6 digits */
#define PART_NUM_PATTERN  "^[A-Z]{2}[0-9]{6}$"

/* Example: 3 letters + dash + 5 digits (e.g., ENG-00123) */
#define PART_NUM_PATTERN  "^[A-Z]{3}-[0-9]{5}$"
```
No other changes to the validation logic are required.

---

## Prerequisites

- Siemens Teamcenter (version 12.x or higher recommended)
- Teamcenter ITK development environment (`TC_ROOT` set)
- GCC / G++ compiler (Linux) or MSVC (Windows)
- POSIX regex library (`<regex.h>`) — standard on Linux; use PCRE on Windows

---

## Important Notes

- **These are research code samples**, demonstrating ITK patterns documented in the Siemens Teamcenter ITK Programmer's Guide. They are intended for educational and reference purposes.
- The `Header.h` files in each folder are **placeholder configurations**. In a real build environment, replace them with your site-specific Teamcenter SDK include paths.
- Always test ITK customisations in a **development or pre-production environment** before deploying to production. A faulty exit handler can affect all users of the Teamcenter server.
- The `CUSTOM_ERR_CODE` (700001) must be registered in your Teamcenter site's error message file for proper localised error display.

---

## Related Research

This code is part of a broader study covering:
- Multi-layered PLM architecture for automotive manufacturing
- PLM performance tuning framework (Baseline → Tune → Validate)
- Digital Thread and Digital Twin integration
- Engineering Change Management (ECR → ECO) workflows
- BOM management (EBOM ↔ MBOM synchronisation)
- Regulatory compliance: ISO 26262, IATF 16949, REACH/RoHS

---

## License

This repository is shared for academic and educational purposes as part of a research paper submission. Please cite the original paper if you reference this work.
