//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50

// Structure representing a single entry in the database
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
} Entry;

// Structure for the index of entries
typedef struct {
    int total_entries;
    Entry entries[MAX_ENTRIES];
} Database;

// Function to initialize the database
void initDatabase(Database* db) {
    db->total_entries = 0;
}

// Function to add an entry to the database
void addEntry(Database* db, int id, const char* name) {
    if (db->total_entries >= MAX_ENTRIES) {
        printf("Database is full; can't add more entries.\n");
        return;
    }
    db->entries[db->total_entries].id = id;
    strncpy(db->entries[db->total_entries].name, name, MAX_NAME_LENGTH);
    db->total_entries++;
    printf("Entry added: ID=%d, Name=%s\n", id, name);
}

// Function to index entries by name
void indexByName(Database* db) {
    for (int i = 0; i < db->total_entries - 1; i++) {
        for (int j = 0; j < db->total_entries - i - 1; j++) {
            if (strcmp(db->entries[j].name, db->entries[j + 1].name) > 0) {
                Entry temp = db->entries[j];
                db->entries[j] = db->entries[j + 1];
                db->entries[j + 1] = temp;
            }
        }
    }
    printf("Entries have been indexed by name.\n");
}

// Function to search for an entry by name
Entry* searchByName(Database* db, const char* name) {
    for (int i = 0; i < db->total_entries; i++) {
        if (strcmp(db->entries[i].name, name) == 0) {
            return &db->entries[i];
        }
    }
    return NULL;
}

// Function to display all entries
void displayEntries(Database* db) {
    printf("\nCurrent Entries in the Database:\n");
    for (int i = 0; i < db->total_entries; i++) {
        printf("ID: %d, Name: %s\n", db->entries[i].id, db->entries[i].name);
    }
}

// Main function to run the artistic database indexing system
int main() {
    Database db;
    initDatabase(&db);

    addEntry(&db, 1, "Alice");
    addEntry(&db, 2, "Bob");
    addEntry(&db, 3, "Charlie");
    addEntry(&db, 4, "David");

    displayEntries(&db);

    indexByName(&db);
    displayEntries(&db);

    char search_name[MAX_NAME_LENGTH];
    printf("\nEnter a name to search for: ");
    fgets(search_name, MAX_NAME_LENGTH, stdin);
    search_name[strcspn(search_name, "\n")] = 0; // Remove newline character

    Entry* found_entry = searchByName(&db, search_name);
    if (found_entry != NULL) {
        printf("Found Entry: ID=%d, Name=%s\n", found_entry->id, found_entry->name);
    } else {
        printf("No entry found with the name '%s'.\n", search_name);
    }

    return 0;
}