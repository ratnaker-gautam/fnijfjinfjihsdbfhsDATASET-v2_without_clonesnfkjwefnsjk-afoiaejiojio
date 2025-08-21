//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValue;

typedef struct {
    KeyValue keys[MAX_NUM_KEYS];
    int num_keys;
} Database;

void initializeDatabase(Database* db) {
    db->num_keys = 0;
}

void addKeyValue(Database* db, const char* key, const char* value) {
    if (db->num_keys >= MAX_NUM_KEYS) {
        printf("Error: database is full.\n");
        return;
    }

    KeyValue kv;
    strcpy(kv.key, key);
    strcpy(kv.value, value);

    db->keys[db->num_keys++] = kv;
}

void searchKeyValue(Database* db, const char* key) {
    for (int i = 0; i < db->num_keys; i++) {
        KeyValue kv = db->keys[i];
        if (strcmp(kv.key, key) == 0) {
            printf("Found key-value pair: %s -> %s\n", kv.key, kv.value);
            return;
        }
    }

    printf("Key not found.\n");
}

int main() {
    Database db;
    initializeDatabase(&db);

    addKeyValue(&db, "name", "John Doe");
    addKeyValue(&db, "age", "30");
    addKeyValue(&db, "city", "New York");

    searchKeyValue(&db, "name");
    searchKeyValue(&db, "address");

    return 0;
}