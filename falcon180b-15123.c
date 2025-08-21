//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100
#define MAX_NUM_KEYS 100
#define MAX_NUM_RECORDS 1000
#define MAX_NUM_INDEXES 10
#define MAX_NUM_INDEX_KEYS 100
#define MAX_NUM_INDEX_RECORDS 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int value;
} Record;

typedef struct {
    char key[MAX_KEY_LENGTH];
    int recordIndex;
} Index;

Record records[MAX_NUM_RECORDS];
Index indexes[MAX_NUM_INDEXES];
int numRecords = 0;
int numIndexes = 0;

void addRecord(char* key, int value) {
    for (int i = 0; i < numRecords; i++) {
        if (strcmp(records[i].key, key) == 0) {
            records[i].value = value;
            return;
        }
    }
    strcpy(records[numRecords].key, key);
    records[numRecords].value = value;
    numRecords++;
}

void addIndex(char* key, int recordIndex) {
    for (int i = 0; i < numIndexes; i++) {
        if (strcmp(indexes[i].key, key) == 0) {
            indexes[i].recordIndex = recordIndex;
            return;
        }
    }
    strcpy(indexes[numIndexes].key, key);
    indexes[numIndexes].recordIndex = recordIndex;
    numIndexes++;
}

void printRecords() {
    for (int i = 0; i < numRecords; i++) {
        printf("Key: %s, Value: %d\n", records[i].key, records[i].value);
    }
}

void printIndexes() {
    for (int i = 0; i < numIndexes; i++) {
        printf("Key: %s, Record Index: %d\n", indexes[i].key, indexes[i].recordIndex);
    }
}

int main() {
    addRecord("Alice", 25);
    addRecord("Bob", 30);
    addRecord("Charlie", 35);
    addRecord("David", 40);
    addIndex("Alice", 0);
    addIndex("Bob", 1);
    addIndex("Charlie", 2);
    addIndex("David", 3);
    printRecords();
    printIndexes();
    return 0;
}