//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_PAGES 1000

struct Book {
    char title[50];
    char author[50];
    int page_count;
    char* pages[MAX_PAGES];
};

struct Library {
    int book_count;
    struct Book books[MAX_BOOKS];
};

void add_book(struct Library* library, char* title, char* author, int page_count, char* pages[]) {
    if (library->book_count >= MAX_BOOKS) {
        printf("Library is full.\n");
        return;
    }
    struct Book* book = &library->books[library->book_count];
    strcpy(book->title, title);
    strcpy(book->author, author);
    book->page_count = page_count;
    for (int i = 0; i < page_count; i++) {
        book->pages[i] = pages[i];
    }
    library->book_count++;
}

void print_book(struct Book* book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Page count: %d\n", book->page_count);
    for (int i = 0; i < book->page_count; i++) {
        printf("Page %d: %s\n", i + 1, book->pages[i]);
    }
}

void print_library(struct Library* library) {
    for (int i = 0; i < library->book_count; i++) {
        print_book(&library->books[i]);
    }
}

int main() {
    struct Library library;
    library.book_count = 0;
    char* pages[] = {
        "Chapter 1",
        "Chapter 2",
        "Chapter 3",
        "Chapter 4",
        "Chapter 5"
    };
    add_book(&library, "The Great Gatsby", "F. Scott Fitzgerald", 5, pages);
    print_library(&library);
    return 0;
}