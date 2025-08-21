//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100

typedef struct {
    int id;
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

Library myLibrary;

void initializeLibrary() {
    myLibrary.count = 0;
}

void addBook(int id, const char* title, const char* author) {
    if (myLibrary.count < MAX_BOOKS) {
        myLibrary.books[myLibrary.count].id = id;
        strncpy(myLibrary.books[myLibrary.count].title, title, TITLE_LENGTH);
        strncpy(myLibrary.books[myLibrary.count].author, author, AUTHOR_LENGTH);
        myLibrary.count++;
        printf("Book added: %s by %s (ID: %d)\n", title, author, id);
    } else {
        printf("Library is full, cannot add more books!\n");
    }
}

int findBookByTitle(const char* title) {
    for (int i = 0; i < myLibrary.count; i++) {
        if (strcmp(myLibrary.books[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

int findBookByAuthor(const char* author) {
    for (int i = 0; i < myLibrary.count; i++) {
        if (strcmp(myLibrary.books[i].author, author) == 0) {
            return i;
        }
    }
    return -1;
}

void displayBook(Book book) {
    printf("ID: %d\nTitle: %s\nAuthor: %s\n", book.id, book.title, book.author);
}

void showLibrary() {
    printf("\n== Library Inventory ==\n");
    for (int i = 0; i < myLibrary.count; i++) {
        displayBook(myLibrary.books[i]);
        printf("---------------------\n");
    }
}

int main() {
    initializeLibrary();

    addBook(1, "The Great Gatsby", "F. Scott Fitzgerald");
    addBook(2, "1984", "George Orwell");
    addBook(3, "To Kill a Mockingbird", "Harper Lee");
    addBook(4, "Pride and Prejudice", "Jane Austen");

    showLibrary();

    char searchTitle[TITLE_LENGTH];
    printf("Enter a book title to search: ");
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove the trailing newline

    int foundIndex = findBookByTitle(searchTitle);
    if (foundIndex != -1) {
        printf("Book found:\n");
        displayBook(myLibrary.books[foundIndex]);
    } else {
        printf("Book not found!\n");
    }

    char searchAuthor[AUTHOR_LENGTH];
    printf("\nEnter an author name to search: ");
    fgets(searchAuthor, AUTHOR_LENGTH, stdin);
    searchAuthor[strcspn(searchAuthor, "\n")] = 0; // Remove the trailing newline

    foundIndex = findBookByAuthor(searchAuthor);
    if (foundIndex != -1) {
        printf("Books by %s:\n", searchAuthor);
        displayBook(myLibrary.books[foundIndex]);
    } else {
        printf("No books found by this author!\n");
    }

    printf("\nThank you for visiting the BookIndex library!\n");
    return 0;
}