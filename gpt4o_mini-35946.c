//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 5
#define TITLE_LENGTH 50

// Struct for Book
typedef struct {
    char title[TITLE_LENGTH];
    int is_borrowed;
} Book;

// Library Structure
typedef struct {
    Book books[MAX_BOOKS];
    int total_books;
} Library;

// Define Error Codes
typedef enum {
    SUCCESS = 0,
    LIBRARY_FULL,
    BOOK_NOT_FOUND,
    BOOK_ALREADY_BORROWED,
    LIBRARY_EMPTY,
    INVALID_OPERATION
} ErrorCode;

// Function to initialize Library
void init_library(Library *lib) {
    lib->total_books = 0;
}

// Function to add a Book
ErrorCode add_book(Library *lib, const char *title) {
    if (lib->total_books >= MAX_BOOKS) {
        return LIBRARY_FULL;
    }
    strncpy(lib->books[lib->total_books].title, title, TITLE_LENGTH);
    lib->books[lib->total_books].is_borrowed = 0;
    lib->total_books++;
    return SUCCESS;
}

// Function to borrow a Book
ErrorCode borrow_book(Library *lib, const char *title) {
    for (int i = 0; i < lib->total_books; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            if (lib->books[i].is_borrowed) {
                return BOOK_ALREADY_BORROWED;
            }
            lib->books[i].is_borrowed = 1;
            return SUCCESS;
        }
    }
    return BOOK_NOT_FOUND;
}

// Function to return a Book
ErrorCode return_book(Library *lib, const char *title) {
    for (int i = 0; i < lib->total_books; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            if (!lib->books[i].is_borrowed) {
                return INVALID_OPERATION;
            }
            lib->books[i].is_borrowed = 0;
            return SUCCESS;
        }
    }
    return BOOK_NOT_FOUND;
}

// Function to print the library state
void print_library_state(const Library *lib) {
    printf("Library State:\n");
    for (int i = 0; i < lib->total_books; i++) {
        printf("Book: '%s', Status: %s\n", lib->books[i].title,
               lib->books[i].is_borrowed ? "Borrowed" : "Available");
    }
}

// Function to get error message
const char* get_error_message(ErrorCode code) {
    switch (code) {
        case SUCCESS:
            return "Operation completed successfully.";
        case LIBRARY_FULL:
            return "Error: Library is full. Cannot add more books.";
        case BOOK_NOT_FOUND:
            return "Error: Book not found in the library.";
        case BOOK_ALREADY_BORROWED:
            return "Error: Book has already been borrowed.";
        case LIBRARY_EMPTY:
            return "Error: Library is empty.";
        case INVALID_OPERATION:
            return "Error: Invalid operation for this book.";
        default:
            return "Unknown error occurred.";
    }
}

// Main Function
int main() {
    Library myLibrary;
    init_library(&myLibrary);

    ErrorCode err;

    // Adding books
    err = add_book(&myLibrary, "1984");
    printf("%s\n", get_error_message(err));

    err = add_book(&myLibrary, "To Kill a Mockingbird");
    printf("%s\n", get_error_message(err));

    err = add_book(&myLibrary, "The Great Gatsby");
    printf("%s\n", get_error_message(err));

    err = add_book(&myLibrary, "Brave New World");
    printf("%s\n", get_error_message(err));

    err = add_book(&myLibrary, "Fahrenheit 451");
    printf("%s\n", get_error_message(err));

    // Attempting to add another book beyond maximum limit
    err = add_book(&myLibrary, "The Catcher in the Rye");
    printf("%s\n", get_error_message(err));

    print_library_state(&myLibrary);

    // Borrowing some books
    err = borrow_book(&myLibrary, "1984");
    printf("%s\n", get_error_message(err));

    err = borrow_book(&myLibrary, "The Great Gatsby");
    printf("%s\n", get_error_message(err));

    // Attempting to borrow the same book again
    err = borrow_book(&myLibrary, "1984");
    printf("%s\n", get_error_message(err));

    print_library_state(&myLibrary);

    // Returning books
    err = return_book(&myLibrary, "1984");
    printf("%s\n", get_error_message(err));

    err = return_book(&myLibrary, "The Catcher in the Rye"); // Simulating return of non-borrowed book
    printf("%s\n", get_error_message(err));

    print_library_state(&myLibrary);

    // Attempting to borrow a book that doesn't exist
    err = borrow_book(&myLibrary, "Moby Dick");
    printf("%s\n", get_error_message(err));

    // Final state of the library
    print_library_state(&myLibrary);

    return EXIT_SUCCESS;
}