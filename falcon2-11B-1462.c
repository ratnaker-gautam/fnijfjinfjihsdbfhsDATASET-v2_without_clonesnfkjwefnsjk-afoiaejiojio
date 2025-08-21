//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Book {
    char title[50];
    char author[50];
    int pages;
};

struct Library {
    int numBooks;
    struct Book* books;
};

void addBook(struct Library* library, char* title, char* author, int pages) {
    if (library->numBooks < 100) {
        struct Book newBook;
        strcpy(newBook.title, title);
        strcpy(newBook.author, author);
        newBook.pages = pages;
        library->books = realloc(library->books, (library->numBooks + 1) * sizeof(struct Book));
        library->books[library->numBooks++] = newBook;
    } else {
        printf("Library is full. Cannot add more books.\n");
    }
}

void removeBook(struct Library* library, char* title) {
    for (int i = 0; i < library->numBooks; i++) {
        if (strcmp(library->books[i].title, title) == 0) {
            for (int j = i; j < library->numBooks - 1; j++) {
                library->books[j] = library->books[j+1];
            }
            library->numBooks--;
            break;
        }
    }
}

void searchBook(struct Library* library, char* title) {
    for (int i = 0; i < library->numBooks; i++) {
        if (strcmp(library->books[i].title, title) == 0) {
            printf("Title: %s\n", library->books[i].title);
            printf("Author: %s\n", library->books[i].author);
            printf("Pages: %d\n", library->books[i].pages);
        }
    }
}

void displayLibrary(struct Library* library) {
    printf("Library:\n");
    for (int i = 0; i < library->numBooks; i++) {
        printf("Title: %s\n", library->books[i].title);
        printf("Author: %s\n", library->books[i].author);
        printf("Pages: %d\n", library->books[i].pages);
    }
}

int main() {
    struct Library library;
    library.numBooks = 0;
    library.books = NULL;

    addBook(&library, "The Great Gatsby", "F. Scott Fitzgerald", 180);
    addBook(&library, "To Kill a Mockingbird", "Harper Lee", 300);
    addBook(&library, "1984", "George Orwell", 320);

    searchBook(&library, "The Great Gatsby");
    searchBook(&library, "1984");

    removeBook(&library, "To Kill a Mockingbird");

    displayLibrary(&library);

    return 0;
}