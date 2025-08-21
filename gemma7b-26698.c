//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    char genre[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, book.title);
            strcpy(books[i].author, book.author);
            strcpy(books[i].genre, book.genre);
            books[i].quantity = book.quantity;
            return;
        }
    }

    printf("Error: Library is full.\n");
}

void searchBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Genre: %s\n", books[i].genre);
            printf("Quantity: %d\n", books[i].quantity);
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    Book book1 = {"The Lord of the Rings: The Fellowship of the Ring", "J.R.R. Tolkien", "Fantasy", 5};
    addBook(book1);

    Book book2 = {"The Hobbit: An Unexpected Journey", "J.R.R. Tolkien", "Fantasy", 3};
    addBook(book2);

    searchBook("The Lord of the Rings: The Fellowship of the Ring");

    searchBook("The Hobbit: An Unexpected Journey");

    return 0;
}