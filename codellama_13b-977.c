//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: detailed
// Ebook reader example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_BOOKS 100
#define MAX_TITLE_LEN 50
#define MAX_AUTHOR_LEN 50
#define MAX_PAGES 1000

// Define structs
typedef struct {
    char title[MAX_TITLE_LEN + 1];
    char author[MAX_AUTHOR_LEN + 1];
    int pages;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int num_books;
} Library;

// Function prototypes
void addBook(Library* lib, Book book);
void removeBook(Library* lib, int index);
void printLibrary(Library lib);

int main() {
    Library library;
    library.num_books = 0;

    // Add books to the library
    Book book1 = {"The C Programming Language", "Dennis Ritchie", 250};
    addBook(&library, book1);

    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 200};
    addBook(&library, book2);

    Book book3 = {"To Kill a Mockingbird", "Harper Lee", 300};
    addBook(&library, book3);

    // Remove a book from the library
    removeBook(&library, 1);

    // Print the library
    printLibrary(library);

    return 0;
}

void addBook(Library* lib, Book book) {
    // Check if the library is full
    if (lib->num_books >= MAX_BOOKS) {
        printf("Library is full.\n");
        return;
    }

    // Add the book to the library
    lib->books[lib->num_books] = book;
    lib->num_books++;
}

void removeBook(Library* lib, int index) {
    // Check if the index is valid
    if (index < 0 || index >= lib->num_books) {
        printf("Invalid index.\n");
        return;
    }

    // Remove the book from the library
    for (int i = index; i < lib->num_books - 1; i++) {
        lib->books[i] = lib->books[i + 1];
    }
    lib->num_books--;
}

void printLibrary(Library lib) {
    printf("Library:\n");
    for (int i = 0; i < lib.num_books; i++) {
        printf("%s by %s (%d pages)\n", lib.books[i].title, lib.books[i].author, lib.books[i].pages);
    }
}