//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} entry_t;

typedef struct {
    entry_t entries[MAX_ENTRIES];
    int num_entries;
} db_t;

void db_init(db_t *db) {
    db->num_entries = 0;
}

int db_add_entry(db_t *db, const char *key, const char *value) {
    if (db->num_entries >= MAX_ENTRIES) {
        return -1;
    }

    strncpy(db->entries[db->num_entries].key, key, MAX_KEY_LENGTH);
    strncpy(db->entries[db->num_entries].value, value, MAX_VALUE_LENGTH);

    db->num_entries++;

    return 0;
}

int db_search_key(db_t *db, const char *key) {
    int i;

    for (i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            return i;
        }
    }

    return -1;
}

char *db_get_value(db_t *db, int index) {
    if (index >= 0 && index < db->num_entries) {
        return db->entries[index].value;
    }

    return NULL;
}

void db_print_entries(db_t *db) {
    int i;

    for (i = 0; i < db->num_entries; i++) {
        printf("%s -> %s\n", db->entries[i].key, db->entries[i].value);
    }
}

int main() {
    db_t db;
    db_init(&db);

    db_add_entry(&db, "apple", "red");
    db_add_entry(&db, "banana", "yellow");
    db_add_entry(&db, "cherry", "red");

    db_print_entries(&db);

    char *value = db_get_value(&db, db_search_key(&db, "banana"));
    printf("banana -> %s\n", value);

    return 0;
}