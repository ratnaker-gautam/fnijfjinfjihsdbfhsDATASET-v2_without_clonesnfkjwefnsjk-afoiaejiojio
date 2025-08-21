//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: calm
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

struct book {
    char title[50];
    char author[50];
    int quantity;
    float price;
};

struct book books[MAX_BOOKS];

void addBook(char*, char*, int, float);
void displayBooks();
void updateBookQuantity(char*, int);
void removeBook(char*);

int main() {
    addBook("The Lord of the Flies", "William Golding", 5, 10.0);
    addBook("To Kill a Mockingbird", "Harper Lee", 8, 12.0);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 2, 15.0);

    displayBooks();

    updateBookQuantity("The Lord of the Flies", 10);

    displayBooks();

    removeBook("To Kill a Mockingbird");

    displayBooks();

    return 0;
}

void addBook(char* title, char* author, int quantity, float price) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, title);
            strcpy(books[i].author, author);
            books[i].quantity = quantity;
            books[i].price = price;
            return;
        }
    }

    printf("Error: Library is full.\n");
}

void displayBooks() {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity > 0) {
            printf("%s by %s, quantity: %d, price: %.2f\n", books[i].title, books[i].author, books[i].quantity, books[i].price);
        }
    }
}

void updateBookQuantity(char* title, int quantity) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Book not found.\n");
}

void removeBook(char* title) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = 0;
            return;
        }
    }

    printf("Error: Book not found.\n");
}