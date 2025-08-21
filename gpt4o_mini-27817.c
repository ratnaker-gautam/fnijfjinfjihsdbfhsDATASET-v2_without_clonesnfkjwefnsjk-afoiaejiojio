//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int year;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Database;

// Function prototypes
void addBook(Database *db, const char *title, const char *author, int year);
void displayBooks(const Database *db);
void searchByTitle(const Database *db, const char *title);
void initializeDatabase(Database *db);

int main() {
    Database db;
    initializeDatabase(&db);

    // Adding some books to the database
    addBook(&db, "The Great Gatsby", "F. Scott Fitzgerald", 1925);
    addBook(&db, "1984", "George Orwell", 1949);
    addBook(&db, "To Kill a Mockingbird", "Harper Lee", 1960);
    addBook(&db, "Pride and Prejudice", "Jane Austen", 1813);

    // Display all books in the database
    printf("All Books in Database:\n");
    displayBooks(&db);

    // Searching for a specific book by title
    char searchTitle[TITLE_LENGTH];
    printf("\nEnter a title to search for: ");
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline character

    searchByTitle(&db, searchTitle);

    return 0;
}

void initializeDatabase(Database *db) {
    db->count = 0;
}

void addBook(Database *db, const char *title, const char *author, int year) {
    if (db->count < MAX_BOOKS) {
        strncpy(db->books[db->count].title, title, TITLE_LENGTH);
        strncpy(db->books[db->count].author, author, AUTHOR_LENGTH);
        db->books[db->count].year = year;
        db->count++;
        printf("Added book: \"%s\" by %s (%d)\n", title, author, year);
    } else {
        printf("Database is full! Cannot add more books.\n");
    }
}

void displayBooks(const Database *db) {
    for (int i = 0; i < db->count; i++) {
        printf("%d. \"%s\" by %s (%d)\n", 
            i + 1, db->books[i].title, db->books[i].author, db->books[i].year);
    }
}

void searchByTitle(const Database *db, const char *title) {
    int found = 0;
    for (int i = 0; i < db->count; i++) {
        if (strcasecmp(db->books[i].title, title) == 0) {
            printf("Found: \"%s\" by %s (%d)\n", 
                db->books[i].title, db->books[i].author, db->books[i].year);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No book found with the title \"%s\".\n", title);
    }
}