# 🎓 Student Management System

> A console-based C++ application to manage student records with **indexed binary file storage**, colorful terminal UI, and full input validation.

---

## 📌 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [How Indexing Works](#how-indexing-works)
- [File Architecture](#file-architecture)
- [Student Fields](#student-fields)
- [Project Structure](#project-structure)
- [Getting Started](#getting-started)
- [How to Use](#how-to-use)
- [Input Validation Rules](#input-validation-rules)
- [Color Coding](#color-coding)
- [Requirements](#requirements)

---

## Overview

The **Student Management System v4.0** is a menu-driven C++ console application with **indexed file handling**. Student records are stored in a binary data file (`students.dat`), and a separate index file (`students.idx`) maps every Roll ID to its exact byte position in the data file — enabling **O(1) direct access** to any record without scanning the entire file.

---

## Features

| Feature | Description |
|---|---|
| ✅ Add Student | Register a new student with 18 fields |
| 🔍 Search by ID | Enter a Roll ID and view that student's full record |
| ✏️ Update Record | Edit a student's details using direct indexed seek |
| 🗑️ Delete Record | Remove a record with index and data file both updated |
| ⚡ Index File | `students.idx` maps Roll ID → byte offset for instant lookup |
| 🎨 Colorful UI | ANSI-colored terminal with section-based card display |
| 🔒 Input Validation | Every field validated before saving |
| 💾 Persistent Storage | Records survive between program runs |

---

## How Indexing Works

### The Problem with No Index
Without an index, every search, update, and delete requires reading the file from the beginning, comparing each record's ID one by one until the target is found. For large datasets this is slow — O(n) per operation.

### The Solution — `students.idx`
A separate index file stores a list of fixed-size entries:

```
struct IndexEntry {
    int  id;      // Roll ID
    long offset;  // Byte position of this record in students.dat
};
```

**On Add:** The program records the byte position (`tellp()`) just before writing the new record, then saves `{id, offset}` into `students.idx`.

**On Search / Update / Delete:** The index is loaded, the matching `offset` is found, and `seekg()` / `seekp()` jumps directly to that byte position in `students.dat` — **no scanning, no looping through records**.

### Operation Complexity

| Operation | Without Index | With Index |
|---|---|---|
| Search | O(n) — scan all records | O(1) — direct seek via offset |
| Update | O(n) — scan to find record | O(1) — seek directly, overwrite |
| Delete | O(n) — scan to find record | O(1) — find offset, skip in rebuild |
| Add | O(1) — always append | O(1) — append + add index entry |

### Index After Delete
When a record is deleted, the data file is rebuilt (temp-file swap) and the **index is rebuilt in the same pass** — each surviving record's new offset is recorded as it is written to the temp file. The old index is fully replaced.

---

## File Architecture

```
students.dat                         students.idx
─────────────────────────────        ──────────────────────
│ Record 0  (Student struct) │        │ { id=101, offset=0   } │
│ Record 1  (Student struct) │        │ { id=205, offset=680 } │
│ Record 2  (Student struct) │        │ { id=312, offset=1360} │
│ ...                        │        │ ...                    │
─────────────────────────────        ──────────────────────

To access Roll ID 205:
  1. Load students.idx → find offset = 680
  2. seekg(680) on students.dat
  3. Read exactly one Student struct
  Done — no other records touched.
```

> ⚠️ Never manually edit `students.dat` or `students.idx` — both are raw binary files. Editing one without the other will corrupt the index.

---

## Student Fields

### 🪪 Identity
| Field | Validation |
|---|---|
| Roll ID | Positive integer, no duplicates (checked via index) |
| Admission No | Non-empty string |
| Full Name | Letters and spaces only |
| Date of Birth | DD/MM/YYYY, year 1980–2015 |
| Age | 15 to 40 |
| Gender | Male / Female / Other |
| Blood Group | A+ A- B+ B- O+ O- AB+ AB- |

### 🎓 Academic
| Field | Validation |
|---|---|
| Department | Letters and spaces only |
| Year | 1 to 4 |
| Section | Single letter (A, B, C...) |
| CGPA | 0.0 to 10.0 |
| Attendance | 0.0 to 100.0 % |

### 📞 Contact
| Field | Validation |
|---|---|
| Phone | Exactly 10 digits |
| Email | Must contain `@` and valid domain |
| Address | Minimum 5 characters |

### 👪 Guardian
| Field | Validation |
|---|---|
| Guardian Name | Letters and spaces only |
| Guardian Phone | Exactly 10 digits |

### 🏠 Residence
| Field | Validation |
|---|---|
| Hostel Status | `Hosteller` or `Day Scholar` |

---

## Project Structure

```
student-management-system/
│
├── student_management.cpp    # Main source file
├── students.dat              # Binary student records (auto-created)
├── students.idx              # Binary index file (auto-created)
└── README.md                 # Project documentation
```

---

## Getting Started

### Prerequisites
- C++ compiler supporting **C++17** or later
  - Linux / macOS: `g++`
  - Windows: MinGW, MSVC, or WSL

### Compilation

**Linux / macOS:**
```bash
g++ -std=c++17 -o sms student_management.cpp
```

**Windows (MinGW):**
```bash
g++ -std=c++17 -o sms.exe student_management.cpp
```

### Running

```bash
./sms          # Linux / macOS
sms.exe        # Windows
```

> ⚠️ ANSI colors render on Linux/macOS terminals natively. On Windows, use **Windows Terminal** for full color support.

---

## How to Use

```
══════════════════════════════════════════════════
          STUDENT MANAGEMENT SYSTEM
══════════════════════════════════════════════════

  [ 1 ]  Add New Student
  [ 2 ]  Search Student by Roll ID
  [ 3 ]  Update Student Record
  [ 4 ]  Delete Student Record
  [ 5 ]  Exit

══════════════════════════════════════════════════
    Choice (1-5):
```

**Option 1 — Add Student**
Enter a unique Roll ID (duplicate check is done against the index instantly). Fill in all fields section by section. The record is appended to `students.dat` and its byte offset is saved to `students.idx`.

**Option 2 — Search Student by Roll ID**
Enter a Roll ID. The index is checked for that ID's byte offset, and `seekg()` jumps directly to that position in `students.dat`. The full record is displayed as a formatted, color-coded card. No other records are read.

**Option 3 — Update Student**
Enter the Roll ID. The index provides the exact offset. The current record is displayed, new details are collected, and `seekp()` overwrites only that record in-place. The index does not need updating since the offset is unchanged.

**Option 4 — Delete Student**
Enter the Roll ID. After confirmation, the data file is rebuilt without that record. The index is rebuilt in the same pass with updated offsets and saved, replacing the old index file.

---

## Input Validation Rules

| Field | Rule |
|---|---|
| Roll ID | Positive integer; checked against index for duplicates |
| Name / Guardian | Letters and spaces only |
| Date of Birth | Strict `DD/MM/YYYY`; year must be 1980–2015 |
| Age | Integer between 15 and 40 |
| Gender | `Male`, `Female`, or `Other` |
| Blood Group | One of: `A+` `A-` `B+` `B-` `O+` `O-` `AB+` `AB-` |
| Department | Letters and spaces only |
| Year | Integer between 1 and 4 |
| Section | Single alphabetic character |
| CGPA | Float between `0.0` and `10.0` |
| Attendance | Float between `0.0` and `100.0` |
| Phone | Exactly 10 numeric digits |
| Email | Must contain `@` and a `.` after it |
| Address | Minimum 5 characters |
| Hostel Status | `Hosteller` or `Day Scholar` |

Invalid input is rejected immediately with a red error banner. The field is re-prompted without discarding other already-entered data.

---

## Color Coding

### CGPA
| Color | Range | Meaning |
|---|---|---|
| 🟢 Green | 8.5 – 10.0 | Excellent |
| 🟡 Yellow | 7.0 – 8.4 | Good |
| 🟠 Orange | 5.0 – 6.9 | Average |
| 🔴 Red | 0.0 – 4.9 | Below average |

### Attendance
| Color | Range | Meaning |
|---|---|---|
| 🟢 Green | 85% – 100% | Good standing |
| 🟡 Yellow | 75% – 84% | Warning |
| 🔴 Red | 0% – 74% | Shortage risk |

---

## Requirements

- C++17 or later
- ANSI-compatible terminal
- No external libraries — standard library only

---

## Version History

| Version | Changes |
|---|---|
| v1.0 | Basic CRUD with binary file, 4 fields |
| v2.0 | ANSI colors, input validation, 18 fields |
| v3.0 | Display all students, guardian + residence fields |
| **v4.0** | **Index file added, O(1) lookup, search by Roll ID** |
