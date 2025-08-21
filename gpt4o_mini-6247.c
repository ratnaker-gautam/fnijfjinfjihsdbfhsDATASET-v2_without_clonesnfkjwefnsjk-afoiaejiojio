//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: active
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
    Book *books[MAX_BOOKS];
    int count;
} BookDatabase;

void initDatabase(BookDatabase *db) {
    db->count = 0;
    for (int i = 0; i < MAX_BOOKS; i++) {
        db->books[i] = NULL;
    }
}

void addBook(BookDatabase *db, int id, const char *title, const char *author) {
    if (db->count >= MAX_BOOKS) {
        printf("Database is full! Cannot add more books.\n");
        return;
    }
    Book *newBook = (Book *)malloc(sizeof(Book));
    newBook->id = id;
    strncpy(newBook->title, title, TITLE_LENGTH);
    strncpy(newBook->author, author, AUTHOR_LENGTH);
    db->books[db->count++] = newBook;
    printf("Book added: ID %d, Title: %s, Author: %s\n", id, title, author);
}

void displayBooks(const BookDatabase *db) {
    printf("\n---- Book List ----\n");
    for (int i = 0; i < db->count; i++) {
        if (db->books[i] != NULL) {
            printf("ID: %d, Title: %s, Author: %s\n", db->books[i]->id, db->books[i]->title, db->books[i]->author);
        }
    }
}

Book* searchBookById(const BookDatabase *db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->books[i] != NULL && db->books[i]->id == id) {
            return db->books[i];
        }
    }
    return NULL;
}

void freeDatabase(BookDatabase *db) {
    for (int i = 0; i < db->count; i++) {
        free(db->books[i]);
    }
    db->count = 0;
}

int main() {
    BookDatabase db;
    initDatabase(&db);

    addBook(&db, 1, "The Catcher in the Rye", "J.D. Salinger");
    addBook(&db, 2, "To Kill a Mockingbird", "Harper Lee");
    addBook(&db, 3, "1984", "George Orwell");
    addBook(&db, 4, "Moby Dick", "Herman Melville");

    displayBooks(&db);

    int searchId;
    printf("\nEnter Book ID to search: ");
    scanf("%d", &searchId);
    
    Book *foundBook = searchBookById(&db, searchId);
    if (foundBook != NULL) {
        printf("Found Book: ID %d, Title: %s, Author: %s\n", foundBook->id, foundBook->title, foundBook->author);
    } else {
        printf("Book with ID %d not found.\n", searchId);
    }

    freeDatabase(&db);
    return 0;
}