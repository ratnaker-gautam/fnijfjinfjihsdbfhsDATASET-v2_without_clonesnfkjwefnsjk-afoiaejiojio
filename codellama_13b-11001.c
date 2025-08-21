//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_KEY_SIZE 1024
#define MAX_VALUE_SIZE 1024
#define MAX_TOTAL_ENTRIES 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Entry;

typedef struct {
    Entry entries[MAX_TOTAL_ENTRIES];
    int num_entries;
} Database;

void init_database(Database *db) {
    db->num_entries = 0;
}

void add_entry(Database *db, const char *key, const char *value) {
    if (db->num_entries < MAX_TOTAL_ENTRIES) {
        Entry entry;
        strcpy(entry.key, key);
        strcpy(entry.value, value);
        db->entries[db->num_entries++] = entry;
    }
}

const char *get_value(Database *db, const char *key) {
    for (int i = 0; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].key, key) == 0) {
            return db->entries[i].value;
        }
    }
    return NULL;
}

void print_database(Database *db) {
    for (int i = 0; i < db->num_entries; i++) {
        printf("Key: %s\nValue: %s\n", db->entries[i].key, db->entries[i].value);
    }
}

int main() {
    Database db;
    init_database(&db);

    add_entry(&db, "key1", "value1");
    add_entry(&db, "key2", "value2");
    add_entry(&db, "key3", "value3");

    printf("Value for key 'key2': %s\n", get_value(&db, "key2"));

    print_database(&db);

    return 0;
}