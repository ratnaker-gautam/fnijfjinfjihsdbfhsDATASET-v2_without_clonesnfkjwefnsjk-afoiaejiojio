//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int count;
} Database;

// Function prototypes
void initDatabase(Database *db);
int addEntry(Database *db, int id, const char *name);
Entry* findEntryById(Database *db, int id);
void displayEntry(Entry *entry);
void displayAllEntries(Database *db);

// Main function
int main() {
    Database db;
    initDatabase(&db);

    // Sample data
    addEntry(&db, 101, "Alice");
    addEntry(&db, 102, "Bob");
    addEntry(&db, 103, "Charlie");

    // Display all entries
    printf("All Entries:\n");
    displayAllEntries(&db);

    // Find an entry by ID
    int toFind = 102;
    Entry *found = findEntryById(&db, toFind);
    printf("\nFinding entry with ID %d:\n", toFind);
    displayEntry(found);

    return 0;
}

// Function to initialize the database
void initDatabase(Database *db) {
    db->count = 0;
}

// Function to add an entry to the database
int addEntry(Database *db, int id, const char *name) {
    if (db->count >= MAX_ENTRIES) {
        printf("Database is full. Cannot add more entries.\n");
        return -1;
    }
    db->entries[db->count].id = id;
    strncpy(db->entries[db->count].name, name, NAME_LENGTH);
    db->count++;
    return 0;
}

// Function to find an entry by ID
Entry* findEntryById(Database *db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->entries[i].id == id) {
            return &db->entries[i];
        }
    }
    printf("Entry with ID %d not found.\n", id);
    return NULL;
}

// Function to display an entry
void displayEntry(Entry *entry) {
    if (entry != NULL) {
        printf("ID: %d, Name: %s\n", entry->id, entry->name);
    }
}

// Function to display all entries in the database
void displayAllEntries(Database *db) {
    for (int i = 0; i < db->count; i++) {
        displayEntry(&db->entries[i]);
    }
}