//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BUFFER_SIZE 1024

// Structure to hold information about the current book
typedef struct {
    char *title;
    char *author;
    int pages;
    int currentPage;
} Book;

// Function to create a new book
Book createBook(char *title, char *author, int pages) {
    Book book;
    book.title = title;
    book.author = author;
    book.pages = pages;
    book.currentPage = 0;
    return book;
}

// Function to read a page from the book
void readPage(Book *book) {
    printf("Page %d of %s by %s\n", book->currentPage + 1, book->title, book->author);
}

// Function to turn the page
void turnPage(Book *book) {
    if (book->currentPage < book->pages - 1) {
        book->currentPage++;
    }
}

// Function to calculate the percentage of the book that has been read
float calculatePercentage(Book *book) {
    float percentage = (book->currentPage * 100) / book->pages;
    return percentage;
}

int main() {
    // Create a new book
    Book book = createBook("The Great Gatsby", "F. Scott Fitzgerald", 300);

    // Set the starting page
    book.currentPage = 100;

    // Read the book
    while (1) {
        readPage(&book);
        turnPage(&book);

        // Check if the user wants to quit
        if (getchar() == EOF) {
            break;
        }
    }

    // Print the final percentage
    printf("You have read %f%% of the book.\n", calculatePercentage(&book));

    return 0;
}