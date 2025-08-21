//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: visionary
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

void createIndex(Index *index) {
    index->numRecords = 0;
}

int addRecord(Index *index, char *key, char *value) {
    if (index->numRecords >= MAX_INDEX_SIZE) {
        printf("Error: Index is full.\n");
        return -1;
    }

    Record record;
    strcpy(record.key, key);
    strcpy(record.value, value);

    index->records[index->numRecords] = record;
    index->numRecords++;

    return 0;
}

int searchIndex(Index *index, char *key) {
    for (int i = 0; i < index->numRecords; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            printf("Found record: %s = %s\n", index->records[i].key, index->records[i].value);
            return 0;
        }
    }

    printf("Record not found.\n");
    return -1;
}

int main() {
    Index index;
    createIndex(&index);

    addRecord(&index, "Name", "John");
    addRecord(&index, "Age", "30");

    searchIndex(&index, "Name");
    searchIndex(&index, "Age");

    return 0;
}