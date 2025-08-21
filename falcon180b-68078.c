//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_INDEXES 1000
#define MAX_KEY_SIZE 50
#define MAX_VALUE_SIZE 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Record;

typedef struct {
    char key[MAX_KEY_SIZE];
    int index;
} Index;

Record records[MAX_RECORDS];
Index indexes[MAX_INDEXES];
int numRecords = 0;
int numIndexes = 0;

void addRecord(char *key, char *value) {
    strcpy(records[numRecords].key, key);
    strcpy(records[numRecords].value, value);
    numRecords++;
}

void addIndex(char *key, int index) {
    strcpy(indexes[numIndexes].key, key);
    indexes[numIndexes].index = index;
    numIndexes++;
}

void printRecords() {
    for (int i = 0; i < numRecords; i++) {
        printf("Record %d:\nKey: %s\nValue: %s\n\n", i, records[i].key, records[i].value);
    }
}

void printIndexes() {
    for (int i = 0; i < numIndexes; i++) {
        printf("Index %d:\nKey: %s\nIndex: %d\n\n", i, indexes[i].key, indexes[i].index);
    }
}

void searchRecords(char *key) {
    for (int i = 0; i < numRecords; i++) {
        if (strcmp(records[i].key, key) == 0) {
            printf("Record found:\nKey: %s\nValue: %s\n\n", records[i].key, records[i].value);
        }
    }
}

int main() {
    addRecord("John", "25");
    addRecord("Jane", "30");
    addRecord("Bob", "40");
    addRecord("Alice", "20");
    addIndex("John", 0);
    addIndex("Jane", 1);
    addIndex("Bob", 2);
    addIndex("Alice", 3);

    printRecords();
    printIndexes();

    searchRecords("John");

    return 0;
}