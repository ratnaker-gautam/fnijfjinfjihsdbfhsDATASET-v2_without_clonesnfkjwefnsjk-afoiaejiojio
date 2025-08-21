//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_ENTRIES 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_NUM_ENTRIES];
    int num_entries;
} Database;

void initDatabase(Database* db) {
    db->num_entries = 0;
}

int addEntry(Database* db, char* key, char* value) {
    if (db->num_entries >= MAX_NUM_ENTRIES) {
        printf("Error: database is full.\n");
        return -1;
    }

    Entry newEntry;
    strncpy(newEntry.key, key, MAX_KEY_LENGTH);
    strncpy(newEntry.value, value, MAX_VALUE_LENGTH);

    db->entries[db->num_entries++] = newEntry;

    return 0;
}

int searchEntry(Database* db, char* key) {
    for (int i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            printf("Key: %s\nValue: %s\n", db->entries[i].key, db->entries[i].value);
            return 0;
        }
    }

    printf("Key not found.\n");
    return -1;
}

int main() {
    Database db;
    initDatabase(&db);

    addEntry(&db, "apple", "red");
    addEntry(&db, "banana", "yellow");
    addEntry(&db, "cherry", "red");

    searchEntry(&db, "apple");
    searchEntry(&db, "orange");

    return 0;
}