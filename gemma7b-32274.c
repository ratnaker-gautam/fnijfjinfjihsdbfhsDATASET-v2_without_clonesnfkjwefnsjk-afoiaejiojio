//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_INDEX_ENTRIES 10

typedef struct Record {
    char name[50];
    int age;
    struct Record* next;
} Record;

typedef struct IndexEntry {
    char key[20];
    struct IndexEntry* next;
} IndexEntry;

Record* head = NULL;
IndexEntry* indexHead = NULL;

void insertRecord(char* name, int age) {
    Record* newRecord = malloc(sizeof(Record));
    strcpy(newRecord->name, name);
    newRecord->age = age;
    newRecord->next = NULL;

    if (head == NULL) {
        head = newRecord;
    } else {
        Record* currentRecord = head;
        while (currentRecord->next) {
            currentRecord = currentRecord->next;
        }
        currentRecord->next = newRecord;
    }

    updateIndex(name);
}

void updateIndex(char* name) {
    IndexEntry* newIndexEntry = malloc(sizeof(IndexEntry));
    strcpy(newIndexEntry->key, name);
    newIndexEntry->next = NULL;

    if (indexHead == NULL) {
        indexHead = newIndexEntry;
    } else {
        IndexEntry* currentIndexEntry = indexHead;
        while (currentIndexEntry->next) {
            currentIndexEntry = currentIndexEntry->next;
        }
        currentIndexEntry->next = newIndexEntry;
    }
}

void searchRecord(char* name) {
    Record* currentRecord = head;
    IndexEntry* currentIndexEntry = indexHead;

    while (currentRecord) {
        if (strcmp(currentRecord->name, name) == 0) {
            printf("Name: %s, Age: %d\n", currentRecord->name, currentRecord->age);
            break;
        }
        currentRecord = currentRecord->next;
    }

    while (currentIndexEntry) {
        if (strcmp(currentIndexEntry->key, name) == 0) {
            printf("Key: %s\n", currentIndexEntry->key);
            break;
        }
        currentIndexEntry = currentIndexEntry->next;
    }
}

int main() {
    insertRecord("John Doe", 25);
    insertRecord("Jane Doe", 30);
    insertRecord("Peter Pan", 12);

    searchRecord("John Doe");
    searchRecord("Jane Doe");

    return 0;
}