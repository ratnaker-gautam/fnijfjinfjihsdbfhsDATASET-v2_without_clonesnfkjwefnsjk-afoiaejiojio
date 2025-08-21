//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to represent a book
typedef struct {
    char *title;
    char *author;
    int pages;
    int current_page;
} Book;

// Function to print the table of contents
void print_toc(Book *books) {
    int i;
    for (i = 0; i < books->current_page; i++) {
        printf("%d. %s (%s)\n", i + 1, books->title, books->author);
    }
}

// Function to read a book
void read_book(Book *books, int page) {
    if (page > books->pages) {
        printf("Page %d does not exist\n", page);
        return;
    }
    if (page == books->current_page) {
        printf("You are already on page %d\n", page);
        return;
    }
    books->current_page = page;
    printf("You are now on page %d\n", page);
    print_toc(books);
    read_book(books, page + 1);
}

int main() {
    Book books[5];
    books[0].title = "The Great Gatsby";
    books[0].author = "F. Scott Fitzgerald";
    books[0].pages = 300;
    books[0].current_page = 0;
    books[1].title = "To Kill a Mockingbird";
    books[1].author = "Harper Lee";
    books[1].pages = 250;
    books[1].current_page = 0;
    books[2].title = "The Catcher in the Rye";
    books[2].author = "J.D. Salinger";
    books[2].pages = 200;
    books[2].current_page = 0;

    // Start the reader
    read_book(books, 0);

    return 0;
}