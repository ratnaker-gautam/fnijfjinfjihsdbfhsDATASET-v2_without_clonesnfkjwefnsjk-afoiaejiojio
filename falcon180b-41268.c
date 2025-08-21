//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_ENTRY_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int numEntries;
} Database;

void initDatabase(Database* db) {
    db->numEntries = 0;
}

void addEntry(Database* db, char* key, char* value) {
    if (db->numEntries >= MAX_ENTRIES) {
        printf("Error: database is full!\n");
        return;
    }

    strncpy(db->entries[db->numEntries].key, key, MAX_KEY_LENGTH);
    strncpy(db->entries[db->numEntries].value, value, MAX_ENTRY_LENGTH);
    db->numEntries++;
}

void printEntries(Database db) {
    printf("Database:\n");
    for (int i = 0; i < db.numEntries; i++) {
        printf("Key: %s\nValue: %s\n", db.entries[i].key, db.entries[i].value);
    }
}

int main() {
    Database db;
    initDatabase(&db);

    addEntry(&db, "Name", "John");
    addEntry(&db, "Age", "25");
    addEntry(&db, "City", "New York");

    printEntries(db);

    return 0;
}