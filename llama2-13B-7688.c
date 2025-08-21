//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_BOOK_SIZE 10000
#define MAX_PAGE_SIZE 100

typedef struct {
    char title[50];
    char author[50];
    char chapter[100];
    int page_count;
    char* content;
} Book;

typedef struct {
    Book book;
    int current_page;
} Ebook;

void init_ebook(Ebook* ebook) {
    ebook->book.title[0] = '\0';
    ebook->book.author[0] = '\0';
    ebook->book.chapter[0] = '\0';
    ebook->current_page = 0;
}

void add_book(Ebook* ebook, const char* title, const char* author, const char* chapter) {
    strcpy(ebook->book.title, title);
    strcpy(ebook->book.author, author);
    strcpy(ebook->book.chapter, chapter);
    ebook->book.page_count = 0;
    ebook->current_page = 0;
}

void turn_page(Ebook* ebook) {
    if (ebook->current_page < ebook->book.page_count - 1) {
        ebook->current_page++;
    }
}

void display_book(Ebook* ebook) {
    printf("Book Title: %s\n", ebook->book.title);
    printf("Author: %s\n", ebook->book.author);
    printf("Chapter: %s\n", ebook->book.chapter);
    printf("Page %d of %d\n", ebook->current_page + 1, ebook->book.page_count);
}

int main() {
    Ebook ebook;
    init_ebook(&ebook);

    // Add a book
    add_book(&ebook, "The Great Gatsby", "F. Scott Fitzgerald", "Chapter 1");

    // Display the book
    display_book(&ebook);

    // Turn the page
    turn_page(&ebook);

    // Display the book again
    display_book(&ebook);

    return 0;
}