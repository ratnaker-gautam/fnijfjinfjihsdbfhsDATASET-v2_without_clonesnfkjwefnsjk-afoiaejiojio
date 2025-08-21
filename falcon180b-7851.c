//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int num_entries;
} Database;

void init_database(Database *db) {
    db->num_entries = 0;
}

int add_entry(Database *db, const char *key, const char *value) {
    if (db->num_entries >= MAX_ENTRIES) {
        return -1;
    }

    strncpy(db->entries[db->num_entries].key, key, MAX_KEY_LENGTH);
    strncpy(db->entries[db->num_entries].value, value, MAX_VALUE_LENGTH);

    db->num_entries++;

    return 0;
}

int search_entry(Database *db, const char *key, char *value) {
    int i;

    for (i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            strncpy(value, db->entries[i].value, MAX_VALUE_LENGTH);
            return 0;
        }
    }

    return -1;
}

int main() {
    Database db;
    init_database(&db);

    add_entry(&db, "name", "John");
    add_entry(&db, "age", "30");
    add_entry(&db, "city", "New York");

    char value[MAX_VALUE_LENGTH];

    search_entry(&db, "name", value);
    printf("Name: %s\n", value);

    search_entry(&db, "age", value);
    printf("Age: %s\n", value);

    search_entry(&db, "city", value);
    printf("City: %s\n", value);

    return 0;
}