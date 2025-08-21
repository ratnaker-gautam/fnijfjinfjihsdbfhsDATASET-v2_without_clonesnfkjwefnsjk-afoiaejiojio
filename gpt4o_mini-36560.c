//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 50
#define AUTHOR_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Database;

// Function to initialize the database
void initDatabase(Database *db) {
    db->count = 0;
}

// Function to add a book
void addBook(Database *db, const char *title, const char *author) {
    if (db->count < MAX_BOOKS) {
        strncpy(db->books[db->count].title, title, TITLE_LENGTH - 1);
        strncpy(db->books[db->count].author, author, AUTHOR_LENGTH - 1);
        db->books[db->count].title[TITLE_LENGTH - 1] = '\0'; // Ensure null termination
        db->books[db->count].author[AUTHOR_LENGTH - 1] = '\0'; // Ensure null termination
        db->count++;
        printf("Book added: '%s' by %s\n", title, author);
    } else {
        printf("Database is full, cannot add more books.\n");
    }
}

// Function to search for a book by title using an index
int searchBookByTitle(Database *db, const char *title) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->books[i].title, title) == 0) {
            return i; // Return the index of the found book
        }
    }
    return -1; // Not found
}

// Function to display a book
void displayBook(const Book *book) {
    printf("Title: '%s', Author: '%s'\n", book->title, book->author);
}

// Function to display all books
void displayAllBooks(Database *db) {
    if (db->count == 0) {
        printf("No books in the database.\n");
        return;
    }
    printf("\n--- Book List ---\n");
    for (int i = 0; i < db->count; i++) {
        displayBook(&db->books[i]);
    }
    printf("------------------\n");
}

// Main function
int main() {
    Database myLibrary;
    initDatabase(&myLibrary);

    // Adding books to the database
    addBook(&myLibrary, "The Great Gatsby", "F. Scott Fitzgerald");
    addBook(&myLibrary, "1984", "George Orwell");
    addBook(&myLibrary, "To Kill a Mockingbird", "Harper Lee");
    addBook(&myLibrary, "The Catcher in the Rye", "J.D. Salinger");
    addBook(&myLibrary, "Brave New World", "Aldous Huxley");

    // Display all books
    displayAllBooks(&myLibrary);

    // Searching for a book
    char searchTitle[TITLE_LENGTH];
    printf("Enter a book title to search: ");
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline character

    int foundIndex = searchBookByTitle(&myLibrary, searchTitle);
    if (foundIndex != -1) {
        printf("Book found:\n");
        displayBook(&myLibrary.books[foundIndex]);
    } else {
        printf("Book not found: '%s'\n", searchTitle);
    }

    return 0;
}