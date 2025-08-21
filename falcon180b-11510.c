//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BOOK_NAME 100

// Structure for a book
typedef struct {
    char name[MAX_BOOK_NAME];
    int pages;
    int chapter;
    int line;
} Book;

// Function to add a book to the list
void addBook(Book books[], int numBooks, char* name, int pages, int chapter, int line) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Maximum number of books reached.\n");
        return;
    }

    strncpy(books[numBooks].name, name, MAX_BOOK_NAME);
    books[numBooks].pages = pages;
    books[numBooks].chapter = chapter;
    books[numBooks].line = line;

    numBooks++;
}

// Function to display the list of books
void displayBooks(Book books[], int numBooks) {
    printf("Books:\n");
    for (int i = 0; i < numBooks; i++) {
        printf("%s - %d pages, %d chapters, %d lines\n", books[i].name, books[i].pages, books[i].chapter, books[i].line);
    }
}

// Function to open a book and display its content
void openBook(Book books[], int numBooks, int bookIndex) {
    if (bookIndex >= numBooks) {
        printf("Error: Book not found.\n");
        return;
    }

    printf("\n%s:\n", books[bookIndex].name);
    for (int i = 0; i < books[bookIndex].pages; i++) {
        for (int j = 0; j < books[bookIndex].chapter; j++) {
            for (int k = 0; k < books[bookIndex].line; k++) {
                printf("Line %d: ", i*books[bookIndex].chapter*books[bookIndex].line + j*books[bookIndex].line + k);
            }
        }
    }
}

int main() {
    Book books[MAX_BOOKS] = {{0}};
    int numBooks = 0;

    // Add some books
    addBook(books, numBooks, "The Great Gatsby", 180, 9, 17);
    addBook(books, numBooks, "To Kill a Mockingbird", 281, 31, 8);
    addBook(books, numBooks, "1984", 328, 3, 10);

    // Display the list of books
    displayBooks(books, numBooks);

    // Open a book
    int bookIndex;
    printf("\nEnter the index of the book you want to open: ");
    scanf("%d", &bookIndex);
    openBook(books, numBooks, bookIndex);

    return 0;
}