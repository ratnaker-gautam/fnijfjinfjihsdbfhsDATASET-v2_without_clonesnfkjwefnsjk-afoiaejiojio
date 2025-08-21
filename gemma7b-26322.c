//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: retro
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

struct Book {
    char title[50];
    char author[50];
    int quantity;
    float price;
};

struct Book book_list[MAX_BOOKS];

void add_book(char *title, char *author, int quantity, float price) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (book_list[i].quantity == 0) {
            strcpy(book_list[i].title, title);
            strcpy(book_list[i].author, author);
            book_list[i].quantity = quantity;
            book_list[i].price = price;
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
            printf("Quantity: %d\n", book_list[i].quantity);
            printf("Price: %.2f\n", book_list[i].price);
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    add_book("The Lord of the Flies", "William Golding", 5, 10.0);
    add_book("The Great Gatsby", "F. Scott Fitzgerald", 2, 12.0);
    add_book("The Joy of Living", "William Shakespeare", 3, 9.0);

    search_book("The Lord of the Flies");

    return 0;
}