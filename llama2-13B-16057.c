//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_NAME 50
#define MAX_AUTHOR 50
#define MAX_PAGES 100

typedef struct {
    char name[MAX_BOOK_NAME];
    char author[MAX_AUTHOR];
    int pages;
} book_t;

book_t current_book;

void init_book(book_t *book) {
    strcpy(book->name, "Untitled");
    strcpy(book->author, "Unknown");
    book->pages = 0;
}

void add_page(book_t *book) {
    book->pages++;
}

void set_book_info(book_t *book, char *name, char *author) {
    strcpy(book->name, name);
    strcpy(book->author, author);
}

void display_book_info() {
    printf("Current Book: %s by %s\n", current_book.name, current_book.author);
    printf("Pages: %d\n", current_book.pages);
}

void turn_page() {
    current_book.pages++;
    display_book_info();
}

int main() {
    book_t book;
    init_book(&book);

    while (1) {
        display_book_info();
        turn_page();
    }

    return 0;
}