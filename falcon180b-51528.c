//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_NUM_KEYS 1000
#define MAX_NUM_VALUES 10000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValue;

typedef struct {
    KeyValue *keys;
    KeyValue *values;
    int numKeys;
    int numValues;
} Database;

void initDatabase(Database *db) {
    db->keys = (KeyValue *)malloc(MAX_NUM_KEYS * sizeof(KeyValue));
    db->values = (KeyValue *)malloc(MAX_NUM_VALUES * sizeof(KeyValue));
    db->numKeys = 0;
    db->numValues = 0;
}

void freeDatabase(Database *db) {
    free(db->keys);
    free(db->values);
}

int addKeyValue(Database *db, char *key, char *value) {
    if (db->numKeys >= MAX_NUM_KEYS || db->numValues >= MAX_NUM_VALUES) {
        return -1;
    }

    KeyValue kv;
    strncpy(kv.key, key, MAX_KEY_SIZE);
    strncpy(kv.value, value, MAX_VALUE_SIZE);

    db->keys[db->numKeys++] = kv;
    db->values[db->numValues++] = kv;

    return 0;
}

int searchKeyValue(Database *db, char *key, char *value) {
    for (int i = 0; i < db->numKeys; i++) {
        if (strcmp(db->keys[i].key, key) == 0) {
            strcpy(value, db->keys[i].value);
            return 0;
        }
    }

    return -1;
}

int main() {
    Database db;
    initDatabase(&db);

    addKeyValue(&db, "name", "John");
    addKeyValue(&db, "age", "30");
    addKeyValue(&db, "city", "New York");

    char value[MAX_VALUE_SIZE];
    searchKeyValue(&db, "name", value);
    printf("Name: %s\n", value);

    searchKeyValue(&db, "address", value);
    printf("Address: %s\n", value);

    freeDatabase(&db);

    return 0;
}