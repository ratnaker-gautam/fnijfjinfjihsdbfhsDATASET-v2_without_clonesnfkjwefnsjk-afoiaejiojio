//Falcon2-11B DATASET v1.0 Category: Music Library Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store library information
typedef struct library {
    char name[100];
    int capacity;
    int books_available;
} Library;

// Function to add a book to the library
void add_book(Library* library, char* title, int quantity) {
    if (library->books_available + quantity > library->capacity) {
        printf("Not enough space in the library! %d books cannot be added.\n", quantity);
    } else {
        library->books_available += quantity;
        printf("Added %d copies of '%s' to the library.\n", quantity, title);
    }
}

// Function to remove a book from the library
void remove_book(Library* library, char* title, int quantity) {
    if (library->books_available - quantity < 0) {
        printf("Cannot remove %d copies of '%s' from the library.\n", quantity, title);
    } else {
        library->books_available -= quantity;
        printf("Removed %d copies of '%s' from the library.\n", quantity, title);
    }
}

// Function to display the current state of the library
void display_library(Library library) {
    printf("Library: %s\n", library.name);
    printf("Capacity: %d\n", library.capacity);
    printf("Books Available: %d\n", library.books_available);
}

int main() {
    Library library;
    strcpy(library.name, "Torvalds Library");
    library.capacity = 100;
    library.books_available = 50;

    char* book_title1 = "Linux Kernel Development";
    char* book_title2 = "Just for Fun";

    add_book(&library, book_title1, 5);
    add_book(&library, book_title2, 10);

    display_library(library);

    remove_book(&library, book_title1, 3);
    remove_book(&library, book_title2, 2);

    display_library(library);

    return 0;
}