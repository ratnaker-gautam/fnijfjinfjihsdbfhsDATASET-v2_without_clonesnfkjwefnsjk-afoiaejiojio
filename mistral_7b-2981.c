//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PAGE_SIZE 1024

typedef struct Page {
    char data[MAX_PAGE_SIZE];
    struct Page *next;
} Page;

typedef struct Book {
    char title[100];
    Page *first_page;
} Book;

void load_page_from_file(FILE *file, Page *page) {
    fgets(page->data, MAX_PAGE_SIZE, file);
    page->next = NULL;
}

Book *create_book(const char *title) {
    Book *book = (Book *)calloc(1, sizeof(Book));
    strcpy(book->title, title);
    book->first_page = NULL;
    return book;
}

void add_page_to_book(Book *book, const char *filename) {
    Page *new_page = (Page *)calloc(1, sizeof(Page));
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        free(new_page);
        return;
    }

    load_page_from_file(file, new_page);

    if (book->first_page == NULL) {
        book->first_page = new_page;
    } else {
        Page *last_page = book->first_page;
        while (last_page->next != NULL) {
            last_page = last_page->next;
        }
        last_page->next = new_page;
    }

    fclose(file);
}

void display_page(const Page *page) {
    printf("\nPage %s:\n%s", __func__, page->data);
}

void next_page(Book *book) {
    if (book->first_page != NULL) {
        Page *current_page = book->first_page;
        while (current_page->next != NULL) {
            current_page = current_page->next;
        }
        display_page(current_page);
        book->first_page = current_page->next;
    } else {
        printf("Error: No pages in the book.\n");
    }
}

void main() {
    Book *my_book = create_book("Example Book");
    add_page_to_book(my_book, "page1.txt");
    add_page_to_book(my_book, "page2.txt");
    add_page_to_book(my_book, "page3.txt");

    next_page(my_book);
    next_page(my_book);
    next_page(my_book);

    free_book(my_book);
}

void free_book(Book *book) {
    Page *current_page = book->first_page;
    Page *next_page;

    while (current_page != NULL) {
        next_page = current_page->next;
        free(current_page);
        current_page = next_page;
    }

    free(book);
}