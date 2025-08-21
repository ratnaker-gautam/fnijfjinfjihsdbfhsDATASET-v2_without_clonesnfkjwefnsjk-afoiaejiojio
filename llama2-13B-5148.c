//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_SIZE 10000
#define MAX_PAGE_SIZE 50

// Structure to hold book information
struct Book {
    char title[50];
    char author[50];
    int pageCount;
    char *text;
};

// Function to initialize a book
void initBook(struct Book *book, char *title, char *author, int pageCount) {
    strcpy(book->title, title);
    strcpy(book->author, author);
    book->pageCount = pageCount;
    book->text = malloc(pageCount * MAX_PAGE_SIZE);
}

// Function to add a page to a book
void addPage(struct Book *book, char *text) {
    int pageNum = book->pageCount++;
    strcat(book->text, pageNum < 10 ? "000000001" : "00000000");
    strcat(book->text, pageNum == 1 ? "Page " : "Page ");
    strcat(book->text, text);
}

// Function to display a book
void displayBook(struct Book *book) {
    printf("Book Title: %s\nAuthor: %s\nPage Count: %d\n", book->title, book->author, book->pageCount);
    for (int i = 0; i < book->pageCount; i++) {
        printf("%s%d", book->text + i * MAX_PAGE_SIZE, i == book->pageCount - 1 ? "\n" : " ");
    }
}

// Function to main entry point
int main() {
    struct Book book;

    // Initialize book with title, author, and page count
    initBook(&book, "The Great Gatsby", "F. Scott Fitzgerald", 200);

    // Add pages to book
    addPage(&book, "In the town of West Egg, there lived a man named Gatsby...");
    addPage(&book, "He was a mysterious man, known for his lavish parties and expensive tastes.");
    addPage(&book, "But little did anyone know, Gatsby had a secret...");

    // Display book
    displayBook(&book);

    return 0;
}