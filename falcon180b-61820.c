//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValuePair;

typedef struct {
    KeyValuePair keyValuePairs[MAX_NUM_KEYS];
    int numKeyValuePairs;
} Database;

void initDatabase(Database* db) {
    db->numKeyValuePairs = 0;
}

void addKeyValuePair(Database* db, char* key, char* value) {
    if (db->numKeyValuePairs >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of key-value pairs reached.\n");
        return;
    }

    strcpy(db->keyValuePairs[db->numKeyValuePairs].key, key);
    strcpy(db->keyValuePairs[db->numKeyValuePairs].value, value);

    db->numKeyValuePairs++;
}

void printKeyValuePairs(Database db) {
    printf("Key-Value Pairs:\n");

    for (int i = 0; i < db.numKeyValuePairs; i++) {
        printf("Key: %s, Value: %s\n", db.keyValuePairs[i].key, db.keyValuePairs[i].value);
    }
}

void sortKeyValuePairs(Database* db, char* sortKey) {
    qsort(db->keyValuePairs, db->numKeyValuePairs, sizeof(KeyValuePair), compareKeyValuePairs(sortKey));
}

int compareKeyValuePairs(char* sortKey, const void* a, const void* b) {
    KeyValuePair kvpA = *(KeyValuePair*)a;
    KeyValuePair kvpB = *(KeyValuePair*)b;

    return strcmp(kvpA.key, kvpB.key);
}

int main() {
    Database db;
    initDatabase(&db);

    addKeyValuePair(&db, "Name", "John");
    addKeyValuePair(&db, "Age", "30");
    addKeyValuePair(&db, "City", "New York");

    printKeyValuePairs(db);

    sortKeyValuePairs(&db, "Age");

    printKeyValuePairs(db);

    return 0;
}