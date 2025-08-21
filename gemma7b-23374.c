//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Book {
    char title[50];
    char author[50];
    char genre[50];
    int quantity;
} Book;

Book books[MAX_SIZE];

void addBook(Book book) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {}
    books[i] = book;
}

void searchBook(char *title) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Genre: %s\n", books[i].genre);
            printf("Quantity: %d\n", books[i].quantity);
            printf("\n");
        }
    }
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", "Fantasy", 10};
    addBook(book1);

    Book book2 = {"To Kill a Mockingbird", "Harper Lee", "Drama", 8};
    addBook(book2);

    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", "Classic", 6};
    addBook(book3);

    searchBook("The Lord of the Flies");

    searchBook("To Kill a Mockingbird");

    searchBook("The Great Gatsby");

    return 0;
}