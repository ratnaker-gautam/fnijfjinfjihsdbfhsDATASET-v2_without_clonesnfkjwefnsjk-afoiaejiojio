//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: futuristic
// Cyborgium: A Futuristic C Ebook Reader

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Book Structure
typedef struct Book {
    char title[100];
    char author[100];
    char text[10000];
    int page;
} Book;

// Menu Options
#define EXIT 0
#define NEXT 1
#define PREV 2
#define GO_TO_PAGE 3

// Function Prototypes
void displayBook(Book book);
void readBook(Book *book);
int getValidPage(int numPages);
void navigateBook(Book *book, int page);

int main() {
    // Create a new book
    Book book = {
        "The Hitchhiker's Guide to the Galaxy",
        "Douglas Adams",
        "Far out in the uncharted backwaters of the unfashionable end of the western spiral arm of the galaxy lies a small, unregarded yellow sun. Or, to be more precise, it is a very small, unregarded yellow sun.",
        1
    };

    // Welcome the user
    printf("Welcome to Cyborgium, the futuristic ebook reader!\n");

    // Display the book
    displayBook(book);

    // Read the book
    readBook(&book);

    return 0;
}

// Display the book
void displayBook(Book book) {
    printf("\n");
    printf("********************************************************\n");
    printf("* Title: %s\n", book.title);
    printf("* Author: %s\n", book.author);
    printf("*------------------------------------------------------*\n");
    printf("%s\n", book.text);
    printf("********************************************************\n");
    printf("\n");
}

// Read the book
void readBook(Book *book) {
    // Display the menu
    int choice;
    do {
        printf("\n");
        printf("--------------------------------------------------------\n");
        printf("1. Next Page\n");
        printf("2. Previous Page\n");
        printf("3. Go to Page\n");
        printf("0. Exit\n");
        printf("--------------------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case NEXT:
                navigateBook(book, book->page + 1);
                break;
            case PREV:
                navigateBook(book, book->page - 1);
                break;
            case GO_TO_PAGE:
                int page = getValidPage(strlen(book->text) / 1000 + 1);
                navigateBook(book, page);
                break;
        }
    } while (choice != EXIT);
}

// Get a valid page number
int getValidPage(int numPages) {
    int page;
    do {
        printf("Enter the page number (1-%d): ", numPages);
        scanf("%d", &page);
    } while (page < 1 || page > numPages);
    return page;
}

// Navigate to a specific page
void navigateBook(Book *book, int page) {
    if (page >= 1 && page <= strlen(book->text) / 1000 + 1) {
        book->page = page;
        displayBook(*book);
    } else {
        printf("\nInvalid page number. Please enter a number between 1 and %d.\n", strlen(book->text) / 1000 + 1);
    }
}