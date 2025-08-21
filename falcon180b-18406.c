//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 1024
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Index;

typedef struct {
    int num_keys;
    Index keys[MAX_NUM_KEYS];
} Database;

void create_index(Database *db, char *key, char *value) {
    Index index;
    strncpy(index.key, key, MAX_KEY_LENGTH);
    strncpy(index.value, value, MAX_VALUE_LENGTH);

    for (int i = 0; i < db->num_keys; i++) {
        if (strcmp(db->keys[i].key, key) == 0) {
            // Key already exists, update value
            strcpy(db->keys[i].value, value);
            return;
        }
    }

    if (db->num_keys >= MAX_NUM_KEYS) {
        printf("Error: Too many keys\n");
        exit(1);
    }

    db->keys[db->num_keys++] = index;
}

void search_index(Database *db, char *key) {
    for (int i = 0; i < db->num_keys; i++) {
        if (strcmp(db->keys[i].key, key) == 0) {
            printf("%s: %s\n", db->keys[i].key, db->keys[i].value);
            return;
        }
    }

    printf("Key not found\n");
}

int main() {
    Database db;
    db.num_keys = 0;

    create_index(&db, "name", "John");
    create_index(&db, "age", "30");
    create_index(&db, "city", "New York");

    search_index(&db, "name");
    search_index(&db, "age");
    search_index(&db, "city");

    return 0;
}