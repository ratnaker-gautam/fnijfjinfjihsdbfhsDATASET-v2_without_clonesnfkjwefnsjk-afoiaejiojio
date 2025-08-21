//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOOK_TITLE_MAX_LENGTH 50
#define CHAPTER_TITLE_MAX_LENGTH 20
#define PARAGRAPH_MAX_LENGTH 100

// Structure to represent a book
typedef struct {
    char title[BOOK_TITLE_MAX_LENGTH];
    char author[50];
    int pageCount;
    int currentPage;
} Book;

// Function to initialize a book
Book initBook(char *title, char *author) {
    Book b;
    strcpy(b.title, title);
    strcpy(b.author, author);
    b.pageCount = 0;
    b.currentPage = 0;
    return b;
}

// Function to add a chapter to a book
void addChapter(Book *b, char *title, int pageCount) {
    b->pageCount += pageCount;
    b->currentPage = 0;
}

// Function to read a page from a book
void readPage(Book *b) {
    printf("Page %d of %d: %s\n", b->currentPage + 1, b->pageCount, b->title);
    b->currentPage++;
}

// Function to jump to a chapter
void jumpToChapter(Book *b, int chapter) {
    if (chapter < 0 || chapter >= b->pageCount) {
        printf("Chapter %d does not exist\n", chapter);
        return;
    }
    b->currentPage = chapter;
}

// Function to display the table of contents
void displayTOC(Book *b) {
    printf("Table of Contents\n");
    for (int i = 0; i < b->pageCount; i++) {
        printf("%d. %s\n", i + 1, b->title);
    }
}

int main() {
    Book book = initBook("The Great Gatsby", "F. Scott Fitzgerald");
    addChapter(&book, "Introduction", 5);
    addChapter(&book, "Chapter 1", 10);
    addChapter(&book, "Chapter 2", 15);
    addChapter(&book, "Chapter 3", 20);
    displayTOC(&book);
    readPage(&book);
    jumpToChapter(&book, 2);
    readPage(&book);
    return 0;
}