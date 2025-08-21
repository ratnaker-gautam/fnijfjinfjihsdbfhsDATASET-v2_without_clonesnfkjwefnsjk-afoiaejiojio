//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 200
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

typedef struct {
    KeyValuePair keyValuePairs[MAX_NUM_KEYS];
    int numKeyValuePairs;
} Database;

int compareStrings(const char* str1, const char* str2) {
    return strcmp(str1, str2);
}

void initializeDatabase(Database* db) {
    db->numKeyValuePairs = 0;
}

void addKeyValuePair(Database* db, const char* key, const char* value) {
    if (db->numKeyValuePairs >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of key-value pairs reached.\n");
        return;
    }

    strncpy(db->keyValuePairs[db->numKeyValuePairs].key, key, MAX_KEY_LENGTH);
    strncpy(db->keyValuePairs[db->numKeyValuePairs].value, value, MAX_VALUE_LENGTH);

    db->numKeyValuePairs++;
}

void printKeyValuePairs(Database* db) {
    for (int i = 0; i < db->numKeyValuePairs; i++) {
        printf("Key: %s\tValue: %s\n", db->keyValuePairs[i].key, db->keyValuePairs[i].value);
    }
}

void sortDatabase(Database* db) {
    qsort(db->keyValuePairs, db->numKeyValuePairs, sizeof(KeyValuePair), compareStrings);
}

int main() {
    Database db;
    initializeDatabase(&db);

    addKeyValuePair(&db, "John", "25");
    addKeyValuePair(&db, "Jane", "30");
    addKeyValuePair(&db, "Bob", "20");

    printKeyValuePairs(&db);

    sortDatabase(&db);

    printKeyValuePairs(&db);

    return 0;
}