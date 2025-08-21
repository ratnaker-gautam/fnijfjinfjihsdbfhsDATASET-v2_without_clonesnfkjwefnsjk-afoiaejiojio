//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_INDEX_SIZE 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Record;

typedef struct {
    Record records[MAX_INDEX_SIZE];
    int numRecords;
} Index;

void createIndex(Index* index) {
    index->numRecords = 0;
}

int addRecord(Index* index, char* key, char* value) {
    if (index->numRecords >= MAX_INDEX_SIZE) {
        return -1;
    }

    Record record;
    strncpy(record.key, key, MAX_KEY_LENGTH);
    strncpy(record.value, value, MAX_VALUE_LENGTH);

    index->records[index->numRecords++] = record;

    return 0;
}

int searchRecord(Index* index, char* key) {
    for (int i = 0; i < index->numRecords; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Index index;
    createIndex(&index);

    addRecord(&index, "John", "Doe");
    addRecord(&index, "Jane", "Doe");
    addRecord(&index, "Bob", "Smith");

    int recordIndex = searchRecord(&index, "Bob");

    if (recordIndex >= 0) {
        printf("Record found: %s\n", index.records[recordIndex].value);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}