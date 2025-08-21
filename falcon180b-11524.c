//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 10000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

typedef struct {
    KeyValuePair *keys;
    int numKeys;
} Database;

void initializeDatabase(Database *db) {
    db->keys = (KeyValuePair *)malloc(MAX_NUM_KEYS * sizeof(KeyValuePair));
    db->numKeys = 0;
}

void addKeyValuePair(Database *db, char *key, char *value) {
    if (db->numKeys >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of key-value pairs reached\n");
        return;
    }

    KeyValuePair kvp;
    strcpy(kvp.key, key);
    strcpy(kvp.value, value);
    db->keys[db->numKeys++] = kvp;
}

void searchKey(Database *db, char *key) {
    int i;
    for (i = 0; i < db->numKeys; i++) {
        if (strcmp(db->keys[i].key, key) == 0) {
            printf("Value for key '%s': %s\n", key, db->keys[i].value);
            return;
        }
    }

    printf("Key not found\n");
}

int main() {
    Database db;
    initializeDatabase(&db);

    addKeyValuePair(&db, "name", "John");
    addKeyValuePair(&db, "age", "30");
    addKeyValuePair(&db, "city", "New York");

    searchKey(&db, "name");
    searchKey(&db, "age");
    searchKey(&db, "city");

    return 0;
}