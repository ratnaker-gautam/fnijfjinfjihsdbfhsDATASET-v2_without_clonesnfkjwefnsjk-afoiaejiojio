//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
} Record;

typedef struct {
    int key;
    int recordIndex;
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_RECORDS];
    int size;
} Index;

void initializeIndex(Index *index) {
    index->size = 0;
}

void addEntryToIndex(Index *index, int key, int recordIndex) {
    if (index->size < MAX_RECORDS) {
        index->entries[index->size].key = key;
        index->entries[index->size].recordIndex = recordIndex;
        index->size++;
    } else {
        printf("Index is full, cannot add more entries.\n");
    }
}

int compareIndexEntry(const void *a, const void *b) {
    return ((IndexEntry *)a)->key - ((IndexEntry *)b)->key;
}

void createIndex(Record *records, int numberOfRecords, Index *index) {
    for (int i = 0; i < numberOfRecords; i++) {
        addEntryToIndex(index, records[i].id, i);
    }
    qsort(index->entries, index->size, sizeof(IndexEntry), compareIndexEntry);
}

int binarySearchIndex(Index *index, int key) {
    int low = 0;
    int high = index->size - 1;

    while (low <= high) {
        int mid = (low + high) / 2;
        if (index->entries[mid].key == key) {
            return index->entries[mid].recordIndex;
        } else if (index->entries[mid].key < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;  // Not found
}

void displayRecord(Record record) {
    printf("ID: %d, Name: %s\n", record.id, record.name);
}

void displayRecords(Record *records, int numberOfRecords) {
    for (int i = 0; i < numberOfRecords; i++) {
        displayRecord(records[i]);
    }
}

void searchRecord(Index *index, Record *records, int key) {
    int indexPosition = binarySearchIndex(index, key);
    if (indexPosition != -1) {
        printf("Record found:\n");
        displayRecord(records[indexPosition]);
    } else {
        printf("Record with ID %d not found.\n", key);
    }
}

int main() {
    Record records[MAX_RECORDS];
    Index index;

    // Sample data
    strcpy(records[0].name, "Alice");
    records[0].id = 1;

    strcpy(records[1].name, "Bob");
    records[1].id = 3;

    strcpy(records[2].name, "Charlie");
    records[2].id = 2;

    int numberOfRecords = 3;

    // Create and display records
    printf("Original Records:\n");
    displayRecords(records, numberOfRecords);

    // Create and sort index
    initializeIndex(&index);
    createIndex(records, numberOfRecords, &index);

    // Search for records
    printf("\nSearching for records by ID:\n");
    searchRecord(&index, records, 1); // Search for Alice
    searchRecord(&index, records, 3); // Search for Bob
    searchRecord(&index, records, 2); // Search for Charlie
    searchRecord(&index, records, 4); // Search for non-existing record

    return 0;
}