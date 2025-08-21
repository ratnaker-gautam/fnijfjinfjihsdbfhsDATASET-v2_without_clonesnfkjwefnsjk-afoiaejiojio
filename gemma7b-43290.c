//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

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

void insertBook(Book book) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].title[0] == '\0') {
            books[i] = book;
            break;
        }
    }
}

void insertAuthor(Author author) {
    for (int i = 0; i < MAX_AUTHORS; i++) {
        if (authors[i].name[0] == '\0') {
            authors[i] = author;
            break;
        }
    }
}

void searchBooks(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            break;
        }
    }
}

void searchAuthors(char *name) {
    for (int i = 0; i < MAX_AUTHORS; i++) {
        if (strcmp(authors[i].name, name) == 0) {
            printf("Name: %s\n", authors[i].name);
            printf("Books written: %d\n", authors[i].books_written);
            break;
        }
    }
}

int main() {
    Book book1 = {"The Matrix Reloaded", "Keanu Reeves", 10};
    Book book2 = {"The Lord of the Rings: The Fellowship of the Ring", "J.R.R. Tolkien", 20};
    Book book3 = {"The Harry Potter and the Sorcerer's Stone", "J.K. Rowling", 15};

    insertBook(book1);
    insertBook(book2);
    insertBook(book3);

    Author author1 = {"Keanu Reeves", 2};
    Author author2 = {"J.R.R. Tolkien", 4};
    Author author3 = {"J.K. Rowling", 3};

    insertAuthor(author1);
    insertAuthor(author2);
    insertAuthor(author3);

    searchBooks("The Matrix Reloaded");
    searchAuthors("J.R.R. Tolkien");

    return 0;
}