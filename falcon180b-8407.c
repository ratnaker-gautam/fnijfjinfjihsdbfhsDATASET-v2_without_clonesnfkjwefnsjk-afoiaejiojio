//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_ENTRIES 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} entry_t;

typedef struct {
    entry_t entries[MAX_ENTRIES];
    int num_entries;
} database_t;

void init_database(database_t *db) {
    db->num_entries = 0;
}

int add_entry(database_t *db, const char *key, const char *value) {
    if (db->num_entries >= MAX_ENTRIES) {
        return -1;
    }

    strncpy(db->entries[db->num_entries].key, key, MAX_KEY_LENGTH);
    strncpy(db->entries[db->num_entries].value, value, MAX_VALUE_LENGTH);

    db->num_entries++;

    return 0;
}

int search_entry(database_t *db, const char *key, char *value, int max_value_length) {
    int i;

    for (i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            strncpy(value, db->entries[i].value, max_value_length);
            return 0;
        }
    }

    return -1;
}

int main() {
    database_t db;
    init_database(&db);

    add_entry(&db, "apple", "red");
    add_entry(&db, "banana", "yellow");
    add_entry(&db, "cherry", "red");

    char value[MAX_VALUE_LENGTH];
    search_entry(&db, "apple", value, MAX_VALUE_LENGTH);
    printf("apple: %s\n", value);

    search_entry(&db, "orange", value, MAX_VALUE_LENGTH);
    printf("orange: %s\n", value);

    return 0;
}