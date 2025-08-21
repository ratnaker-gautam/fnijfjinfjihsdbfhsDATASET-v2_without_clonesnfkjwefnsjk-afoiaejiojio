//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 1000
#define MAX_NUM_VALUES 10000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

typedef struct {
    int numKeys;
    KeyValuePair keys[MAX_NUM_KEYS];
} Record;

typedef struct {
    int numRecords;
    Record records[MAX_NUM_VALUES];
} Database;

void initializeDatabase(Database *db) {
    db->numRecords = 0;
}

int addRecord(Database *db, char *key, char *value) {
    if (db->numRecords >= MAX_NUM_VALUES) {
        return -1;
    }

    Record *record = &db->records[db->numRecords];
    strcpy(record->keys[record->numKeys].key, key);
    strcpy(record->keys[record->numKeys].value, value);
    record->numKeys++;
    db->numRecords++;

    return 0;
}

int searchRecord(Database *db, char *key, char *value) {
    for (int i = 0; i < db->numRecords; i++) {
        Record *record = &db->records[i];
        for (int j = 0; j < record->numKeys; j++) {
            if (strcmp(record->keys[j].key, key) == 0) {
                strcpy(value, record->keys[j].value);
                return 0;
            }
        }
    }

    return -1;
}

int main() {
    Database db;
    initializeDatabase(&db);

    addRecord(&db, "John", "Doe");
    addRecord(&db, "Jane", "Doe");
    addRecord(&db, "Bob", "Smith");

    char value[MAX_VALUE_LENGTH];
    searchRecord(&db, "John", value);
    printf("Value for John: %s\n", value);

    searchRecord(&db, "Alice", value);
    if (strcmp(value, "") == 0) {
        printf("No record found for Alice\n");
    } else {
        printf("Value for Alice: %s\n", value);
    }

    return 0;
}