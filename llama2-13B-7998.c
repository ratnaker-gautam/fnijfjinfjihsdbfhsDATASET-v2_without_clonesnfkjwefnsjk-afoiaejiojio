//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: satisfied
// CEbook Reader - A Delightful Reading Experience

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOOK_TITLE "The Adventures of Sherlock Holmes"
#define AUTHOR "Sir Arthur Conan Doyle"
#define PAGE_COUNT 300

typedef struct {
    char title[50];
    char author[50];
    int pageCount;
} Book;

Book currentBook;

void initBook(Book *book) {
    strcpy(book->title, BOOK_TITLE);
    strcpy(book->author, AUTHOR);
    book->pageCount = PAGE_COUNT;
}

void turnPage(int page) {
    if (page < 1 || page > PAGE_COUNT) {
        printf("Invalid page number. Please try again.\n");
        return;
    }

    printf("Page %d of %d\n", page, PAGE_COUNT);
}

void displayBook() {
    printf("Currently reading: %s by %s\n", currentBook.title, currentBook.author);
    printf("Page %d of %d\n", currentBook.pageCount, PAGE_COUNT);
}

int main() {
    Book book;
    initBook(&book);

    while (1) {
        displayBook();
        int page = getchar();
        turnPage(page);
    }

    return 0;
}