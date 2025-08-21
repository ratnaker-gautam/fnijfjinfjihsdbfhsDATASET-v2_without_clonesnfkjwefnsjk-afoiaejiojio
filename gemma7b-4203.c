//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_AUTHORS 50

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

typedef struct Author {
    char name[50];
    int books_written;
} Author;

Book books[MAX_BOOKS];
Author authors[MAX_AUTHORS];

void add_book(Book book) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (books[i].title[0] == '\0') {
            books[i] = book;
            return;
        }
    }

    printf("Error: Library is full!\n");
}

void add_author(Author author) {
    int i = 0;
    for (i = 0; i < MAX_AUTHORS; i++) {
        if (authors[i].name[0] == '\0') {
            authors[i] = author;
            return;
        }
    }

    printf("Error: Author list is full!\n");
}

void search_book(char *title) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            return;
        }
    }

    printf("Book not found!\n");
}

void search_author(char *name) {
    int i = 0;
    for (i = 0; i < MAX_AUTHORS; i++) {
        if (strcmp(authors[i].name, name) == 0) {
            printf("Name: %s\n", authors[i].name);
            printf("Books written: %d\n", authors[i].books_written);
            return;
        }
    }

    printf("Author not found!\n");
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 50};
    Book book2 = {"To Kill a Mockingbird", "Harper Lee", 20};
    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 30};

    Author author1 = {"William Golding", 2};
    Author author2 = {"Harper Lee", 1};
    Author author3 = {"F. Scott Fitzgerald", 2};

    add_book(book1);
    add_book(book2);
    add_book(book3);

    add_author(author1);
    add_author(author2);
    add_author(author3);

    search_book("The Lord of the Flies");
    search_author("William Golding");

    return 0;
}