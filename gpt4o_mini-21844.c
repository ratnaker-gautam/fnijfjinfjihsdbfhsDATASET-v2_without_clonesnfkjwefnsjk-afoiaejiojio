//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100
#define GENRE_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    char genre[GENRE_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Database;

void initialize_database(Database *db) {
    db->count = 0;
}

void add_book(Database *db, const char *title, const char *author, const char *genre) {
    if (db->count < MAX_BOOKS) {
        strncpy(db->books[db->count].title, title, TITLE_LENGTH);
        strncpy(db->books[db->count].author, author, AUTHOR_LENGTH);
        strncpy(db->books[db->count].genre, genre, GENRE_LENGTH);
        db->count++;
        printf("Book added: %s by %s [%s]\n", title, author, genre);
    } else {
        printf("Database is full, can't add more books.\n");
    }
}

void search_by_title(Database *db, const char *title) {
    printf("Searching for books with title containing: '%s'\n", title);
    for (int i = 0; i < db->count; i++) {
        if (strstr(db->books[i].title, title) != NULL) {
            printf("Found: %s by %s [%s]\n", db->books[i].title, db->books[i].author, db->books[i].genre);
        }
    }
}

void search_by_author(Database *db, const char *author) {
    printf("Searching for books by author: '%s'\n", author);
    for (int i = 0; i < db->count; i++) {
        if (strstr(db->books[i].author, author) != NULL) {
            printf("Found: %s by %s [%s]\n", db->books[i].title, db->books[i].author, db->books[i].genre);
        }
    }
}

void search_by_genre(Database *db, const char *genre) {
    printf("Searching for books in genre: '%s'\n", genre);
    for (int i = 0; i < db->count; i++) {
        if (strstr(db->books[i].genre, genre) != NULL) {
            printf("Found: %s by %s [%s]\n", db->books[i].title, db->books[i].author, db->books[i].genre);
        }
    }
}

void list_books(Database *db) {
    printf("Listing all books in the database:\n");
    for (int i = 0; i < db->count; i++) {
        printf("%s by %s [%s]\n", db->books[i].title, db->books[i].author, db->books[i].genre);
    }
}

int main() {
    Database db;
    initialize_database(&db);

    add_book(&db, "The Great Gatsby", "F. Scott Fitzgerald", "Classic");
    add_book(&db, "To Kill a Mockingbird", "Harper Lee", "Fiction");
    add_book(&db, "1984", "George Orwell", "Dystopian");
    add_book(&db, "Brave New World", "Aldous Huxley", "Dystopian");
    add_book(&db, "Moby Dick", "Herman Melville", "Adventure");

    list_books(&db);
    
    search_by_title(&db, "1984");
    search_by_author(&db, "Harper Lee");
    search_by_genre(&db, "Dystopian");

    return 0;
}