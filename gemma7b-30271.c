//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[20];
    char author[20];
    int quantity;
    double price;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
    int i = 0;
    for (; i < MAX_BOOKS && books[i].title[0] != '\0'; i++) {}
    books[i] = book;
}

void searchBook(char *title) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            printf("Price: %.2lf\n", books[i].price);
            break;
        }
    }
    if (books[i].title[0] == '\0') {
        printf("Book not found.\n");
    }
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 20, 10.0};
    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 15, 12.0};
    Book book3 = {"To Kill a Mockingbird", "Harper Lee", 10, 15.0};

    addBook(book1);
    addBook(book2);
    addBook(book3);

    searchBook("The Lord of the Flies");

    return 0;
}