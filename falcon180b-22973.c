//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LEN 32
#define MAX_NUM_KEYS 10
#define MAX_VALUE_LEN 1024
#define MAX_NUM_VALUES 100

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    Record records[MAX_NUM_VALUES];
    int numRecords;
} Index;

void createIndex(Index *index) {
    index->numRecords = 0;
}

int addRecord(Index *index, char *key, char *value) {
    if (index->numRecords >= MAX_NUM_VALUES) {
        printf("Error: Index is full.\n");
        return -1;
    }

    Record *record = &index->records[index->numRecords];
    strncpy(record->key, key, MAX_KEY_LEN);
    strncpy(record->value, value, MAX_VALUE_LEN);
    index->numRecords++;

    return 0;
}

int searchIndex(Index *index, char *key) {
    for (int i = 0; i < index->numRecords; i++) {
        Record *record = &index->records[i];
        if (strcmp(record->key, key) == 0) {
            printf("Found record with key '%s'.\n", key);
            printf("Value: %s\n", record->value);
            return 0;
        }
    }

    printf("Record not found.\n");
    return -1;
}

int main() {
    Index index;
    createIndex(&index);

    addRecord(&index, "John", "25");
    addRecord(&index, "Jane", "30");
    addRecord(&index, "Bob", "40");

    searchIndex(&index, "John");
    searchIndex(&index, "Jane");
    searchIndex(&index, "Bob");

    return 0;
}