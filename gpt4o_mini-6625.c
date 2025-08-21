//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100

typedef struct {
    int id;
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Database;

void init_database(Database *db) {
    db->count = 0;
}

void add_book(Database *db) {
    if (db->count >= MAX_BOOKS) {
        printf("Database is full, cannot add more books.\n");
        return;
    }
    
    Book *new_book = &db->books[db->count];
    
    new_book->id = db->count + 1; // simple id generation
    printf("Enter book title: ");
    getchar(); // consume trailing newline
    fgets(new_book->title, MAX_TITLE_LENGTH, stdin);
    new_book->title[strcspn(new_book->title, "\n")] = 0; // remove newline
    
    printf("Enter book author: ");
    fgets(new_book->author, MAX_AUTHOR_LENGTH, stdin);
    new_book->author[strcspn(new_book->author, "\n")] = 0; // remove newline

    db->count++;
    printf("Book added successfully: %s by %s (ID: %d)\n", new_book->title, new_book->author, new_book->id);
}

void display_books(const Database *db) {
    if (db->count == 0) {
        printf("No books available in the database.\n");
        return;
    }
    
    printf("\nBooks in Database:\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Title: %s, Author: %s\n", db->books[i].id, db->books[i].title, db->books[i].author);
    }
}

void search_book(const Database *db) {
    if (db->count == 0) {
        printf("No books available for searching.\n");
        return;
    }
    
    char search_term[MAX_TITLE_LENGTH];
    printf("Enter title or author to search: ");
    getchar(); // consume newline
    fgets(search_term, MAX_TITLE_LENGTH, stdin);
    search_term[strcspn(search_term, "\n")] = 0; // remove newline
    
    printf("Search results for: '%s'\n", search_term);
    int found = 0;
    for (int i = 0; i < db->count; i++) {
        if (strstr(db->books[i].title, search_term) || strstr(db->books[i].author, search_term)) {
            printf("ID: %d, Title: %s, Author: %s\n", db->books[i].id, db->books[i].title, db->books[i].author);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No matching records found.\n");
    }
}

void delete_book(Database *db) {
    if (db->count == 0) {
        printf("No books available to delete.\n");
        return;
    }
    
    int id;
    printf("Enter the ID of the book to delete: ");
    scanf("%d", &id);

    if (id < 1 || id > db->count) {
        printf("Invalid ID, please try again.\n");
        return;
    }

    for (int i = id - 1; i < db->count - 1; i++) {
        db->books[i] = db->books[i + 1]; // shift books to the left
    }
    
    db->count--;
    printf("Book with ID %d has been deleted successfully.\n", id);
}

void display_menu() {
    printf("\nBook Database Menu:\n");
    printf("1. Add Book\n");
    printf("2. Display Books\n");
    printf("3. Search Book\n");
    printf("4. Delete Book\n");
    printf("5. Exit\n");
}

int main() {
    Database db;
    init_database(&db);
    
    int choice;
    do {
        display_menu();
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_book(&db);
                break;
            case 2:
                display_books(&db);
                break;
            case 3:
                search_book(&db);
                break;
            case 4:
                delete_book(&db);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}