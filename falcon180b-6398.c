//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000
#define MAX_NUM_VALUES 10000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} key_value_pair;

typedef struct {
    int num_keys;
    key_value_pair keys[MAX_NUM_KEYS];
} database;

void init_database(database* db) {
    db->num_keys = 0;
}

void add_key_value(database* db, char* key, char* value) {
    if (db->num_keys >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of keys reached.\n");
        return;
    }

    strncpy(db->keys[db->num_keys].key, key, MAX_KEY_LENGTH);
    strncpy(db->keys[db->num_keys].value, value, MAX_VALUE_LENGTH);

    db->num_keys++;
}

int search_key(database* db, char* key) {
    for (int i = 0; i < db->num_keys; i++) {
        if (strcmp(db->keys[i].key, key) == 0) {
            return i;
        }
    }

    return -1;
}

char* get_value(database* db, char* key) {
    int index = search_key(db, key);

    if (index == -1) {
        return NULL;
    }

    return db->keys[index].value;
}

void print_database(database* db) {
    printf("Database:\n");
    printf("-----------------\n");

    for (int i = 0; i < db->num_keys; i++) {
        printf("%s -> %s\n", db->keys[i].key, db->keys[i].value);
    }

    printf("-----------------\n");
}

int main() {
    database db;
    init_database(&db);

    add_key_value(&db, "apple", "red");
    add_key_value(&db, "banana", "yellow");
    add_key_value(&db, "orange", "orange");

    print_database(&db);

    char* value = get_value(&db, "apple");
    printf("Value of apple: %s\n", value);

    return 0;
}