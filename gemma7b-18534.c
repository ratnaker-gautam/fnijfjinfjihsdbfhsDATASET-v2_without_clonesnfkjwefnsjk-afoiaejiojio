//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

struct Book {
    char title[50];
    char author[50];
    char genre[50];
    int quantity;
};

struct Book book_list[MAX_BOOKS];

void add_book(char *title, char *author, char *genre, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (book_list[i].quantity == 0) {
            strcpy(book_list[i].title, title);
            strcpy(book_list[i].author, author);
            strcpy(book_list[i].genre, genre);
            book_list[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Library is full!\n");
}

void search_book(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(book_list[i].title, title) == 0) {
            printf("Title: %s\n", book_list[i].title);
            printf("Author: %s\n", book_list[i].author);
            printf("Genre: %s\n", book_list[i].genre);
            printf("Quantity: %d\n", book_list[i].quantity);
            return;
        }
    }

    printf("Book not found!\n");
}

void update_book(char *title, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(book_list[i].title, title) == 0) {
            book_list[i].quantity = quantity;
            return;
        }
    }

    printf("Book not found!\n");
}

void delete_book(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(book_list[i].title, title) == 0) {
            book_list[i].quantity = 0;
            return;
        }
    }

    printf("Book not found!\n");
}

int main() {
    add_book("The Lord of the Rings: The Fellowship of the Ring", "J.R.R. Tolkien", "Fantasy", 5);
    add_book("The Hobbit: An Unexpected Journey", "J.R.R. Tolkien", "Fantasy", 3);
    add_book("The Harry Potter and the Sorcerer's Stone", "J.K. Rowling", "Fantasy", 7);

    search_book("The Lord of the Rings: The Fellowship of the Ring");
    update_book("The Hobbit: An Unexpected Journey", 4);
    delete_book("The Harry Potter and the Sorcerer's Stone");

    search_book("The Lord of the Rings: The Fellowship of the Ring");

    return 0;
}