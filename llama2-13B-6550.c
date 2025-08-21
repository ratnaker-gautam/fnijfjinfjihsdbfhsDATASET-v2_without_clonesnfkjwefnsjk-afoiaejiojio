//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: artistic
// The Great Library of Alexandria
// A Place of Knowledge and Wonder

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

// Structure to represent a book
typedef struct {
    char title[50];
    char author[50];
    int year;
} book;

// Function to add a book to the library
void add_book(book *books, int num_books, char title[50], char author[50], int year) {
    int i;
    for (i = 0; i < num_books; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Error: Book already exists in the library!\n");
            return;
        }
    }
    strcpy(books[num_books].title, title);
    strcpy(books[num_books].author, author);
    books[num_books].year = year;
    num_books++;
}

// Function to search for a book in the library
int search_book(book *books, int num_books, char title[50]) {
    int i;
    for (i = 0; i < num_books; i++) {
        if (strcmp(books[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to remove a book from the library
void remove_book(book *books, int num_books, int index) {
    if (index < 0 || index >= num_books) {
        printf("Error: Index out of range!\n");
        return;
    }
    memmove(books + index, books + index + 1, (num_books - index - 1) * sizeof(book));
    num_books--;
}

// Function to display the library
void display_library(book *books, int num_books) {
    int i;
    for (i = 0; i < num_books; i++) {
        printf("%d. %s by %s (%d)\n", i + 1, books[i].title, books[i].author, books[i].year);
    }
}

int main() {
    int num_books = 0;
    book books[50];

    // Add books to the library
    add_book(books, num_books, "The Great Gatsby", "F. Scott Fitzgerald", 1925);
    add_book(books, num_books, "To Kill a Mockingbird", "Harper Lee", 1960);
    add_book(books, num_books, "Pride and Prejudice", "Jane Austen", 1813);

    // Search for a book in the library
    int index = search_book(books, num_books, "To Kill a Mockingbird");
    if (index != -1) {
        printf("Found %s by %s (%d)\n", books[index].title, books[index].author, books[index].year);
    } else {
        printf("Book not found in the library\n");
    }

    // Remove a book from the library
    remove_book(books, num_books, 1);

    // Display the library
    display_library(books, num_books);

    return 0;
}