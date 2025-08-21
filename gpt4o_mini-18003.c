//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int size;
} Database;

// Function prototypes
void initializeDatabase(Database* db);
void addItem(Database* db, const char* key, const char* value);
void searchItem(const Database* db, const char* key);
void displayDatabase(const Database* db);

int main() {
    Database db;
    initializeDatabase(&db);

    addItem(&db, "name", "John Doe");
    addItem(&db, "email", "john.doe@example.com");
    addItem(&db, "age", "30");
    addItem(&db, "city", "New York");

    printf("Current Database:\n");
    displayDatabase(&db);

    printf("\nSearching for key 'email':\n");
    searchItem(&db, "email");

    printf("\nSearching for key 'age':\n");
    searchItem(&db, "age");

    printf("\nSearching for key 'country':\n");
    searchItem(&db, "country");

    return 0;
}

// Initialize the database
void initializeDatabase(Database* db) {
    db->size = 0;
}

// Add an item to the database
void addItem(Database* db, const char* key, const char* value) {
    if (db->size < MAX_ITEMS) {
        strcpy(db->items[db->size].key, key);
        strcpy(db->items[db->size].value, value);
        db->size++;
    } else {
        printf("Database full! Cannot add more items.\n");
    }
}

// Search for an item by key
void searchItem(const Database* db, const char* key) {
    for (int i = 0; i < db->size; i++) {
        if (strcmp(db->items[i].key, key) == 0) {
            printf("Found: %s -> %s\n", db->items[i].key, db->items[i].value);
            return;
        }
    }
    printf("Key '%s' not found in the database.\n", key);
}

// Display all items in the database
void displayDatabase(const Database* db) {
    for (int i = 0; i < db->size; i++) {
        printf("%s: %s\n", db->items[i].key, db->items[i].value);
    }
}