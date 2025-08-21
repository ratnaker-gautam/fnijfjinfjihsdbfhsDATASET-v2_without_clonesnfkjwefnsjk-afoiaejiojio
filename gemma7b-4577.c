//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
    struct Book* next;
} Book;

Book* head = NULL;

void addBook(char* title, char* author, int quantity) {
    Book* newBook = malloc(sizeof(Book));
    strcpy(newBook->title, title);
    strcpy(newBook->author, author);
    newBook->quantity = quantity;
    newBook->next = NULL;

    if (head == NULL) {
        head = newBook;
    } else {
        Book* temp = head;
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = newBook;
    }
}

void searchBook(char* title) {
    Book* temp = head;
    while (temp) {
        if (strcmp(temp->title, title) == 0) {
            printf("Title: %s\n", temp->title);
            printf("Author: %s\n", temp->author);
            printf("Quantity: %d\n", temp->quantity);
            break;
        }
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("Book not found.\n");
    }
}

void main() {
    addBook("The Lord of the Rings: The Fellowship of the Ring", "J.R.R. Tolkien", 5);
    addBook("The Hobbit: An Unexpected Journey", "J.R.R. Tolkien", 3);
    addBook("The Harry Potter and the Sorcerer's Stone", "J.K. Rowling", 2);

    searchBook("The Lord of the Rings: The Fellowship of the Ring");
    searchBook("The Hobbit: An Unexpected Journey");
    searchBook("The Harry Potter and the Sorcerer's Stone");
    searchBook("Book not found");

    return 0;
}