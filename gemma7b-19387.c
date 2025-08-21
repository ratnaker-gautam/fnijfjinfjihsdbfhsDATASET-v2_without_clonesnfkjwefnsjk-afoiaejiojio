//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Book {
    char title[20];
    char author[20];
    int quantity;
} Book;

Book books[MAX_SIZE];

void initializeBooks() {
    for (int i = 0; i < MAX_SIZE; i++) {
        books[i].quantity = 0;
    }
}

void addBook(char *title, char *author, int quantity) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, title);
            strcpy(books[i].author, author);
            books[i].quantity = quantity;
            return;
        }
    }

    printf("Error: The library is full.\n");
}

void displayBooks() {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (books[i].quantity > 0) {
            printf("%s by %s, quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
        }
    }
}

int main() {
    initializeBooks();

    addBook("The Lord of the Flies", "William Golding", 5);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 3);
    addBook("The Hobbit", "J.R.R. Tolkien", 2);

    displayBooks();

    return 0;
}