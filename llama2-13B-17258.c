//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_BOOK_LENGTH 100000
#define MAX_PAGES 50

typedef struct Book {
    char title[50];
    char author[50];
    char content[MAX_BOOK_LENGTH];
} Book;

typedef struct Page {
    char number;
    char content[100];
} Page;

Book current_book;
Page current_page;
int page_count;

void init_book(Book *book, char *title, char *author) {
    strcpy(book->title, title);
    strcpy(book->author, author);
    book->content[0] = '\0';
}

void add_page(Page *page, char *content) {
    strcpy(page->content, content);
    page->number = page_count++;
}

void next_page(void) {
    if (current_page.number < page_count - 1) {
        current_page.number++;
        current_page.content[0] = '\0';
    }
}

void display_book(Book *book) {
    printf("Book Title: %s\n", book->title);
    printf("Book Author: %s\n", book->author);
    printf("Page %d: %s\n", current_page.number, current_page.content);
}

int main(void) {
    current_book.title[0] = '\0';
    current_book.author[0] = '\0';
    current_page.number = 0;
    current_page.content[0] = '\0';

    init_book(&current_book, "The Adventures of Alice", "Lewis Carroll");

    add_page(&current_page, "Once upon a time, in a land far away...");
    add_page(&current_page, "There lived a girl named Alice who was always curious.");
    add_page(&current_page, "One day, she fell down a rabbit hole and entered a strange world.");

    while (1) {
        display_book(&current_book);
        next_page();
    }

    return 0;
}