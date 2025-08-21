//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: grateful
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
} BookDatabase;

// Function declarations
void initializeDatabase(BookDatabase *db);
void addBook(BookDatabase *db, const char *title, const char *author);
void displayBooks(const BookDatabase *db);
void searchBookByTitle(const BookDatabase *db, const char *title);
void freeResources(BookDatabase *db);

int main() {
    BookDatabase myDatabase;
    initializeDatabase(&myDatabase);

    printf("Welcome to the Book Database System!\n");
    char choice;
    do {
        printf("\nMenu:\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book by Title\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        choice = getchar();
        getchar(); // Consume newline character
        
        switch (choice) {
            case '1': {
                char title[TITLE_LENGTH];
                char author[AUTHOR_LENGTH];
                printf("Enter Book Title: ");
                fgets(title, TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = '\0'; // Remove newline
                printf("Enter Author Name: ");
                fgets(author, AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = '\0'; // Remove newline
                addBook(&myDatabase, title, author);
                printf("Thank you! Book \"%s\" by \"%s\" added successfully!\n", title, author);
                break;
            }
            case '2':
                displayBooks(&myDatabase);
                break;
            case '3': {
                char title[TITLE_LENGTH];
                printf("Enter Book Title to Search: ");
                fgets(title, TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = '\0'; // Remove newline
                searchBookByTitle(&myDatabase, title);
                break;
            }
            case '4':
                printf("Thank you for using the Book Database System! Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != '4');

    freeResources(&myDatabase);
    return 0;
}

void initializeDatabase(BookDatabase *db) {
    db->count = 0;
    printf("Database initialized successfully. We are grateful for your contributions!\n");
}

void addBook(BookDatabase *db, const char *title, const char *author) {
    if (db->count < MAX_BOOKS) {
        strncpy(db->books[db->count].title, title, TITLE_LENGTH);
        strncpy(db->books[db->count].author, author, AUTHOR_LENGTH);
        db->count++;
    } else {
        printf("Database is full! We appreciate your continued interest!\n");
    }
}

void displayBooks(const BookDatabase *db) {
    if (db->count == 0) {
        printf("The database is currently empty. Thank you for considering contributing!\n");
        return;
    }
    printf("\nList of Books:\n");
    for (int i = 0; i < db->count; i++) {
        printf("%d. %s by %s\n", i + 1, db->books[i].title, db->books[i].author);
    }
}

void searchBookByTitle(const BookDatabase *db, const char *title) {
    printf("Searching for \"%s\"...\n", title);
    for (int i = 0; i < db->count; i++) {
        if (strcasecmp(db->books[i].title, title) == 0) {
            printf("Found: %s by %s\n", db->books[i].title, db->books[i].author);
            return;
        }
    }
    printf("No book found with the title \"%s\". Thank you for your patience!\n", title);
}

void freeResources(BookDatabase *db) {
    // In this simple example, we don't have dynamic memory to free,
    // but this function can ensure cleanliness. Thank you for being organized!
}