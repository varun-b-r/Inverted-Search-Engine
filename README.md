# INVERTED SEARCH PROJECT

## Overview

The Inverted Search Project is implemented in C using data structures such as hash tables and linked lists.

The main objective of this project is to create an inverted index that stores unique words along with the filenames in which they appear and their respective occurrence counts.

It allows users to create, display, search, update, and save the database efficiently.

## Features

- **Create Database:** Creates an inverted index from the given input text files.
- **Display Database:** Displays all unique words, their hash indices, filenames, and occurrence counts.
- **Search Database:** Searches for a particular word and displays the files containing it.
- **Save Database:** Saves the database information into a backup file.
- **Update Database:** Adds a new input file to the existing database.
- **Duplicate File Validation:** Prevents duplicate filenames from being inserted.
- **File Validation:** Checks whether input files exist, can be opened, and are non-empty.
- **Memory Allocation Handling:** Handles dynamic memory allocation failures.

## Data Structures Used

### 1. Hash Table

- Uses 27 indices (0–26).
- Alphabetic characters A–Z are mapped to indices 1–26.
- Numbers and special characters are mapped to index 0.

### 2. Main Linked List

- Stores unique words.
- Maintains the number of files containing each word.
- Points to the corresponding sub linked list.

### 3. Sub Linked List

- Stores filenames.
- Maintains the occurrence count of each word in a particular file.

### 4. File Linked List

- Stores the names of validated input files.
- Helps in managing and updating the database.

## Technologies Used

- Programming Language: C
- Compiler: GCC
- Operating System: Linux (Ubuntu)
- Data Structures: Hash Table and Singly Linked Lists
- Concepts: Pointers, Dynamic Memory Allocation, File Handling, String Handling

## Project Structure

INVERTED_SEARCH_PROJECT/
│
└── Code/
    ├── main.c
    ├── inverted.h
    ├── inverted.c
    ├── create.c
    ├── display.c
    ├── search.c
    ├── update.c
    ├── save.c
    ├── Makefile
    ├── README.md
    ├── file1.txt
    ├── file2.txt
    └── file3.txt

## Compilation

Compile the project using the Makefile:
make

Alternatively, compile manually using GCC:
gcc *.c -Wall -Wextra -Wpedantic -o a.out


## Execution

Run the executable by passing input text files as command-line arguments:
./a.out file1.txt file2.txt file3.txt

## Menu Options

After executing the program, the following menu is displayed:

========================================
       INVERTED SEARCH PROJECT
========================================

Select your operation:

[1] Create Database
[2] Display Database
[3] Save Database
[4] Search Database
[5] Update Database
[6] Exit
```

### Operations

1. Create Database – Creates the database using the input files.
2. Display Database – Displays the complete database.
3. Save Database – Saves the database into a backup file.
4. Search Database – Searches for a specific word.
5. Update Database – Adds a new file to the existing database.
6. Exit – Terminates the application.

## Sample Input

**file1.txt**
hello world hello embedded

**file2.txt**
hello c programming world

**file3.txt**
hello embedded systems hello


## Sample Database Output

Word        : hello
File Count  : 3

File        : file1.txt
Occurrences : 2

File        : file2.txt
Occurrences : 1

File        : file3.txt
Occurrences : 2

## Concepts Learned

- Implementation of hash tables.
- Singly linked list operations.
- Dynamic memory allocation using malloc().
- Pointer manipulation and linked list traversal.
- File handling using fopen(), fscanf(), fprintf(), and fclose().
- String comparison using strcmp().
- Command-line argument handling.
- Modular programming in C.
- Compilation using GCC and Makefile.

## Author

**Varun B R**
Electronics and Communication Engineering

/*
Example
Suppose you modify search.c in VS Code.
1. Save the file.
2. Open the terminal.
3. Run:
git add .
git commit -m "Improved search functionality"
git push


Now your GitHub repository will contain the latest changes.
*/

