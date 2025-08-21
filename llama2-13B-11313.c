//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_BOOK_NAME_LENGTH 20
#define MAX_AUTHOR_NAME_LENGTH 20
#define MAX_PAGE_COUNT 100

typedef struct {
    char book_name[MAX_BOOK_NAME_LENGTH];
    char author_name[MAX_AUTHOR_NAME_LENGTH];
    int page_count;
} book_info_t;

book_info_t current_book;

void init_book(book_info_t *book) {
    strcpy(book->book_name, "Untitled");
    strcpy(book->author_name, "Unknown");
    book->page_count = 0;
}

void add_page(book_info_t *book) {
    book->page_count++;
}

void set_book_info(book_info_t *book, char *book_name, char *author_name) {
    strcpy(book->book_name, book_name);
    strcpy(book->author_name, author_name);
}

void print_book_info(book_info_t *book) {
    printf("Book Name: %s\n", book->book_name);
    printf("Author Name: %s\n", book->author_name);
    printf("Page Count: %d\n", book->page_count);
}

int main() {
    book_info_t book;

    init_book(&book);

    char book_name[] = "The Great Gatsby";
    char author_name[] = "F. Scott Fitzgerald";

    set_book_info(&book, book_name, author_name);

    add_page(&book);
    add_page(&book);
    add_page(&book);

    print_book_info(&book);

    return 0;
}