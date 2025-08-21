//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} Database;

// Function declarations
void initializeDatabase(Database *db);
void addEntry(Database *db, const char *key, const char *value);
const char* getValue(Database *db, const char *key);
void displayDatabase(const Database *db);

int main() {
    Database db;
    initializeDatabase(&db);
    
    addEntry(&db, "Name", "Alice");
    addEntry(&db, "Age", "30");
    addEntry(&db, "Occupation", "Engineer");
    
    printf("Current Database Entries:\n");
    displayDatabase(&db);
    
    char searchKey[MAX_KEY_LENGTH];
    printf("\nEnter a key to search for: ");
    fgets(searchKey, MAX_KEY_LENGTH, stdin);
    searchKey[strcspn(searchKey, "\n")] = 0; // Remove newline character
    
    const char *result = getValue(&db, searchKey);
    if (result) {
        printf("Value for '%s': %s\n", searchKey, result);
    } else {
        printf("Key '%s' not found in the database.\n", searchKey);
    }

    return 0;
}

void initializeDatabase(Database *db) {
    db->count = 0;
}

void addEntry(Database *db, const char *key, const char *value) {
    if (db->count >= MAX_ENTRIES) {
        printf("Database is full! Cannot add more entries.\n");
        return;
    }
    strcpy(db->entries[db->count].key, key);
    strcpy(db->entries[db->count].value, value);
    db->count++;
    printf("Added entry: %s -> %s\n", key, value);
}

const char* getValue(Database *db, const char *key) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            return db->entries[i].value;
        }
    }
    return NULL; // Not found
}

void displayDatabase(const Database *db) {
    for (int i = 0; i < db->count; i++) {
        printf("%s : %s\n", db->entries[i].key, db->entries[i].value);
    }
}