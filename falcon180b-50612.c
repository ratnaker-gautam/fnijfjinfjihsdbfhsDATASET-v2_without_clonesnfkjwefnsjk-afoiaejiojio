//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 100
#define MAX_NUM_VALUES 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} entry_t;

typedef struct {
    entry_t entries[MAX_NUM_KEYS];
    int num_entries;
} database_t;

void init_database(database_t* db) {
    db->num_entries = 0;
}

void add_entry(database_t* db, char* key, char* value) {
    if (db->num_entries >= MAX_NUM_KEYS) {
        printf("Error: database is full.\n");
        return;
    }

    strcpy(db->entries[db->num_entries].key, key);
    strcpy(db->entries[db->num_entries].value, value);

    db->num_entries++;
}

void search_entry(database_t* db, char* key) {
    int i;

    for (i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            printf("Value: %s\n", db->entries[i].value);
            return;
        }
    }

    printf("Entry not found.\n");
}

int main() {
    database_t db;
    init_database(&db);

    add_entry(&db, "apple", "red");
    add_entry(&db, "banana", "yellow");
    add_entry(&db, "cherry", "red");

    search_entry(&db, "apple");
    search_entry(&db, "orange");

    return 0;
}