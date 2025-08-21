//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: beginner-friendly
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
} BookDatabase;

// Function prototypes
void initializeDatabase(BookDatabase *db);
void addBook(BookDatabase *db);
void viewBooks(const BookDatabase *db);
void searchBook(const BookDatabase *db, const char *title);

int main() {
    BookDatabase db;
    initializeDatabase(&db);
    
    int choice;
    do {
        printf("\n--- Book Database ---\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Search Book\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Clear newline character from buffer

        switch (choice) {
            case 1:
                addBook(&db);
                break;
            case 2:
                viewBooks(&db);
                break;
            case 3: {
                char title[TITLE_LENGTH];
                printf("Enter the title of the book to search: ");
                fgets(title, TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0;  // Remove newline
                searchBook(&db, title);
                break;
            }
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}

void initializeDatabase(BookDatabase *db) {
    db->count = 0;
}

void addBook(BookDatabase *db) {
    if (db->count >= MAX_BOOKS) {
        printf("Database is full! Cannot add more books.\n");
        return;
    }

    Book *newBook = &db->books[db->count];
    printf("Enter the title of the book: ");
    fgets(newBook->title, TITLE_LENGTH, stdin);
    newBook->title[strcspn(newBook->title, "\n")] = 0;  // Remove newline

    printf("Enter the author of the book: ");
    fgets(newBook->author, AUTHOR_LENGTH, stdin);
    newBook->author[strcspn(newBook->author, "\n")] = 0;  // Remove newline

    printf("Enter the year of publication: ");
    scanf("%d", &newBook->year);
    getchar();  // Clear newline character from buffer

    db->count++;
    printf("Book added successfully!\n");
}

void viewBooks(const BookDatabase *db) {
    if (db->count == 0) {
        printf("No books in the database.\n");
        return;
    }

    printf("\n--- List of Books ---\n");
    for (int i = 0; i < db->count; i++) {
        Book *book = &db->books[i];
        printf("Title: %s, Author: %s, Year: %d\n", book->title, book->author, book->year);
    }
}

void searchBook(const BookDatabase *db, const char *title) {
    for (int i = 0; i < db->count; i++) {
        Book *book = &db->books[i];
        if (strcasecmp(book->title, title) == 0) {
            printf("Book found! Title: %s, Author: %s, Year: %d\n", book->title, book->author, book->year);
            return;
        }
    }
    printf("Book not found!\n");
}