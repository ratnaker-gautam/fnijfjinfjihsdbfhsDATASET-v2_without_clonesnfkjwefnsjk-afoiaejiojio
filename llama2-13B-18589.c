//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PAGES 500
#define MAX_WORDS_PER_PAGE 20
#define MIN_FONT_SIZE 10
#define MAX_FONT_SIZE 24

typedef struct {
    char title[100];
    char author[100];
    int pages;
    int words_per_page;
    int font_size;
} Book;

Book current_book;

void init_book(Book *book) {
    strcpy(book->title, "Untitled");
    strcpy(book->author, "Anonymous");
    book->pages = 0;
    book->words_per_page = 0;
    book->font_size = MIN_FONT_SIZE;
}

void add_word(Book *book, char word[]) {
    if (book->words_per_page >= MAX_WORDS_PER_PAGE) {
        book->pages++;
        book->words_per_page = 0;
    }
    book->words_per_page++;
    strcat(book->title, word);
}

void increase_font_size(Book *book) {
    if (book->font_size < MAX_FONT_SIZE) {
        book->font_size++;
    }
}

void decrease_font_size(Book *book) {
    if (book->font_size > MIN_FONT_SIZE) {
        book->font_size--;
    }
}

void print_book(Book *book) {
    printf("Title: %s\nAuthor: %s\nPages: %d\nWords per page: %d\nFont size: %d\n", book->title, book->author, book->pages, book->words_per_page, book->font_size);
}

int main() {
    Book book;
    init_book(&book);

    char word[100];
    while (1) {
        printf("Add word: ");
        fgets(word, 100, stdin);
        add_word(&book, word);

        printf("Increase font size? (y/n): ");
        char input[10];
        fgets(input, 10, stdin);
        if (strcmp(input, "y\n") == 0) {
            increase_font_size(&book);
        } else if (strcmp(input, "n\n") == 0) {
            decrease_font_size(&book);
        }

        print_book(&book);
    }

    return 0;
}