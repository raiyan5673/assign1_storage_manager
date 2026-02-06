CS 525 – Programming Assignment I
Storage Manager
Student: Raiyan Siddiqui

------------------------------------------------------------
Overview
------------------------------------------------------------
This assignment implements a simple storage manager that supports
page-based file access. The storage manager allows creating, opening,
closing, reading, and writing fixed-size pages to disk.

Each page has a fixed size defined by PAGE_SIZE (4096 bytes). The
implementation follows the interface provided in storage_mgr.h and
uses standard C file I/O.

------------------------------------------------------------
Design and Approach
------------------------------------------------------------
- Each page file is treated as a sequence of fixed-size pages.
- Files are managed using FILE* stored in mgmtInfo.
- Metadata such as totalNumPages and curPagePos is stored in
  the SM_FileHandle structure.
- New files are initialized with one empty page filled with zero bytes.
- Read and write operations use fseek and fread/fwrite.

------------------------------------------------------------
Code Structure
------------------------------------------------------------
dberror.c / dberror.h
  - Error handling and return codes

storage_mgr.c / storage_mgr.h
  - Storage manager implementation and interface

test_assign1_1.c
  - Provided test cases

test_helper.h
  - Test macros

Makefile
  - Builds the test_assign1 executable

------------------------------------------------------------
How to Build and Run
------------------------------------------------------------
1. Navigate to the assign1 directory
2. Run:
   make
3. Run:
   ./test_assign1     (Linux / macOS / WSL)
   test_assign1.exe   (Windows)

------------------------------------------------------------
Expected Output
------------------------------------------------------------
All tests should pass with no FAILED messages.

------------------------------------------------------------
Video Demonstration
------------------------------------------------------------
A short video demonstrating compilation and execution is available at:
https://www.loom.com/share/351b1969bd98465d8bcf5af75142a842 


