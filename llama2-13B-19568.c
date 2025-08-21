//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define BOOK_TITLE_MAX_LEN 50
#define PAGE_TOTAL 300

typedef struct {
    char title[BOOK_TITLE_MAX_LEN];
    int pages[PAGE_TOTAL];
} Book;

void init_book(Book *book) {
    int i;
    for (i = 0; i < PAGE_TOTAL; i++) {
        book->pages[i] = 0;
    }
}

void add_page(Book *book, int page_num) {
    if (book->pages[page_num] == 0) {
        book->pages[page_num] = 1;
    } else {
        book->pages[page_num]++;
    }
}

void increase_page(Book *book, int page_num) {
    book->pages[page_num]++;
}

void decrease_page(Book *book, int page_num) {
    if (book->pages[page_num] > 0) {
        book->pages[page_num]--;
    }
}

void display_book(Book *book) {
    int i;
    for (i = 0; i < PAGE_TOTAL; i++) {
        if (book->pages[i] > 0) {
            printf("%d", book->pages[i]);
        }
    }
}

int main() {
    Book book;
    init_book(&book);

    // Example usage:
    add_page(&book, 10);
    add_page(&book, 20);
    add_page(&book, 30);
    increase_page(&book, 10);
    decrease_page(&book, 20);

    display_book(&book);

    return 0;
}