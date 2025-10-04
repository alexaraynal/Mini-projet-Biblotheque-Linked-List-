# Bibliothèque C Project

This is a simple C program to manage a library of books.

## Features

- Load books from a file
- Display the library
- Search for a book by number, title, or author
- Add, remove, and merge books
- List books with multiple copies

## Files

- `main.c` — main menu and program logic
- `biblioLC.c`, `biblioLC.h` — library and book data structures
- `entreeSortieLC.c`, `entreeSortieLC.h` — input/output functions
- `Makefile` — to compile the project

## Compilation

Use the provided Makefile:

```bash
make
./prog <filename> <number_of_lines>
