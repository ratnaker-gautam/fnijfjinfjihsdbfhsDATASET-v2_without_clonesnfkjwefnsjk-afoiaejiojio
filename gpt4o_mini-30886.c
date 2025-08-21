//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    float score;
} Record;

typedef struct {
    int id;
    int index;
} IndexEntry;

typedef struct {
    IndexEntry entries[MAX_RECORDS];
    int count;
} Index;

void createRecord(Record *record, int id, const char *name, float score) {
    record->id = id;
    strncpy(record->name, name, NAME_LENGTH);
    record->score = score;
}

void addToIndex(Index *index, int id, int recordIndex) {
    index->entries[index->count].id = id;
    index->entries[index->count].index = recordIndex;
    index->count++;
}

int compareIndexEntries(const void *a, const void *b) {
    IndexEntry *entryA = (IndexEntry *)a;
    IndexEntry *entryB = (IndexEntry *)b;
    return (entryA->id - entryB->id);
}

void createIndex(Index *index, Record *records, int recordCount) {
    for (int i = 0; i < recordCount; i++) {
        addToIndex(index, records[i].id, i);
    }
    qsort(index->entries, index->count, sizeof(IndexEntry), compareIndexEntries);
}

int binarySearchIndex(Index *index, int id) {
    int low = 0;
    int high = index->count - 1;
    
    while (low <= high) {
        int mid = low + (high - low) / 2;
        
        if (index->entries[mid].id == id) {
            return index->entries[mid].index;
        }
        if (index->entries[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    
    return -1;  // Not found
}

void printRecord(const Record *record) {
    printf("ID: %d, Name: %s, Score: %.2f\n", record->id, record->name, record->score);
}

void printAllRecords(Record *records, int count) {
    for (int i = 0; i < count; i++) {
        printRecord(&records[i]);
    }
}

void printIndex(Index *index) {
    printf("\nIndex Entries:\n");
    for (int i = 0; i < index->count; i++) {
        printf("ID: %d, Record Index: %d\n", index->entries[i].id, index->entries[i].index);
    }
}

int main() {
    Record records[MAX_RECORDS];
    Index index = {.count = 0};
    int recordCount = 0;

    // Creating some records
    createRecord(&records[recordCount++], 101, "Alice Green", 90.5);
    createRecord(&records[recordCount++], 102, "Bob Brown", 85.0);
    createRecord(&records[recordCount++], 103, "Charlie White", 92.0);
    createRecord(&records[recordCount++], 104, "David Black", 88.0);
    createRecord(&records[recordCount++], 105, "Eve Gray", 95.0);

    // Create index from records
    createIndex(&index, records, recordCount);
    
    // Print all records
    printf("All Records:\n");
    printAllRecords(records, recordCount);
    
    // Print index
    printIndex(&index);

    // Test searching in index
    int searchId = 103;
    int foundIndex = binarySearchIndex(&index, searchId);
    
    if (foundIndex != -1) {
        printf("\nFound Record for ID %d:\n", searchId);
        printRecord(&records[foundIndex]);
    } else {
        printf("\nRecord with ID %d not found.\n", searchId);
    }

    return 0;
}