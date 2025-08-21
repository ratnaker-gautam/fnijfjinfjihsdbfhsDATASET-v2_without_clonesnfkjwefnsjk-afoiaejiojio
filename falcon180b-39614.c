//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

// Define the structure of each entry
typedef struct {
    char *key;
    int value;
} Entry;

// Define the structure of the database
typedef struct {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} Database;

// Initialize the database
void init_database(Database *db) {
    db->num_entries = 0;
}

// Insert an entry into the database
void insert_entry(Database *db, char *key, int value) {
    if (db->num_entries >= MAX_ENTRIES) {
        printf("Error: database is full\n");
        return;
    }

    Entry new_entry = {key, value};
    db->entries[db->num_entries++] = new_entry;
}

// Search for an entry in the database
Entry* search_entry(Database *db, char *key) {
    for (int i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            return &db->entries[i];
        }
    }

    return NULL;
}

// Delete an entry from the database
void delete_entry(Database *db, char *key) {
    Entry *entry = search_entry(db, key);

    if (entry == NULL) {
        printf("Error: entry not found\n");
        return;
    }

    memmove(entry, entry + 1, sizeof(Entry) * (db->num_entries - 1));
    db->num_entries--;
}

// Print the contents of the database
void print_database(Database *db) {
    for (int i = 0; i < db->num_entries; i++) {
        printf("%s -> %d\n", db->entries[i].key, db->entries[i].value);
    }
}

int main() {
    Database db;
    init_database(&db);

    insert_entry(&db, "apple", 1);
    insert_entry(&db, "banana", 2);
    insert_entry(&db, "cherry", 3);

    print_database(&db);

    Entry *entry = search_entry(&db, "banana");
    if (entry!= NULL) {
        printf("Value of banana: %d\n", entry->value);
    }

    delete_entry(&db, "banana");

    print_database(&db);

    return 0;
}