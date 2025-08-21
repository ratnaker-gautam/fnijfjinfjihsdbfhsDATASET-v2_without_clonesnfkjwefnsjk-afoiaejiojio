//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

Book books[MAX_SIZE];

void insertBook(Book book) {
    int i = 0;
    for (i = 0; i < MAX_SIZE; i++) {
        if (books[i].quantity == 0) {
            books[i] = book;
            return;
        }
    }

    printf("Error: Book insertion failed.\n");
}

void searchBook(char *title) {
    int i = 0;
    for (i = 0; i < MAX_SIZE; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Book title: %s\n", books[i].title);
            printf("Book author: %s\n", books[i].author);
            printf("Book quantity: %d\n", books[i].quantity);
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 20};
    insertBook(book1);

    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 15};
    insertBook(book2);

    Book book3 = {"To Kill a Mockingbird", "Harper Lee", 10};
    insertBook(book3);

    searchBook("The Lord of the Flies");

    searchBook("The Great Gatsby");

    searchBook("To Kill a Mockingbird");

    return 0;
}