//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 80
#define MAX_BOOK_SIZE 10000
#define MAX_NUM_BOOKS 100

typedef struct {
    char title[MAX_LINE_SIZE];
    char author[MAX_LINE_SIZE];
    char isbn[MAX_LINE_SIZE];
} book_t;

typedef struct {
    book_t books[MAX_NUM_BOOKS];
    int num_books;
} library_t;

void add_book(library_t* lib, char* title, char* author, char* isbn) {
    if (lib->num_books >= MAX_NUM_BOOKS) {
        printf("Error: Library is full.\n");
        return;
    }

    strcpy(lib->books[lib->num_books].title, title);
    strcpy(lib->books[lib->num_books].author, author);
    strcpy(lib->books[lib->num_books].isbn, isbn);

    lib->num_books++;
}

void remove_book(library_t* lib, int index) {
    if (index < 0 || index >= lib->num_books) {
        printf("Error: Invalid book index.\n");
        return;
    }

    lib->num_books--;
    for (int i = index; i < lib->num_books; i++) {
        lib->books[i] = lib->books[i+1];
    }
}

void print_book(const book_t* book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("ISBN: %s\n\n", book->isbn);
}

void print_library(const library_t* lib) {
    printf("Library:\n");
    for (int i = 0; i < lib->num_books; i++) {
        print_book(&lib->books[i]);
    }
}

int main() {
    library_t lib;
    lib.num_books = 0;

    add_book(&lib, "The Great Gatsby", "F. Scott Fitzgerald", "9780743273565");
    add_book(&lib, "To Kill a Mockingbird", "Harper Lee", "9780060935467");
    add_book(&lib, "1984", "George Orwell", "9780451524935");

    print_library(&lib);

    remove_book(&lib, 1);

    print_library(&lib);

    return 0;
}