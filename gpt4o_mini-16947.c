//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    float score;
} Record;

typedef struct {
    int key; // Index key (id)
    int recordIndex; // Index of the record in the records array
} Index;

// Function to compare two records based on the id
int compareRecords(const void *a, const void *b) {
    Record *recordA = (Record *)a;
    Record *recordB = (Record *)b;
    return recordA->id - recordB->id;
}

// Function to create an index for the records
void createIndex(Record *records, Index *indexArray, int recordCount) {
    for (int i = 0; i < recordCount; i++) {
        indexArray[i].key = records[i].id;
        indexArray[i].recordIndex = i;
    }
    qsort(indexArray, recordCount, sizeof(Index), (int (*)(const void*, const void*))compareRecords);
}

// Function to search for a record using binary search on the index
Record* searchById(Index *indexArray, Record *records, int recordCount, int searchId) {
    int left = 0, right = recordCount - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (indexArray[mid].key == searchId) {
            return &records[indexArray[mid].recordIndex];
        }
        if (indexArray[mid].key < searchId) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return NULL; // Not found
}

void displayRecord(Record *record) {
    if (record != NULL) {
        printf("ID: %d, Name: %s, Score: %.2f\n", record->id, record->name, record->score);
    } else {
        printf("Record not found!\n");
    }
}

int main() {
    Record records[MAX_RECORDS];
    Index indexArray[MAX_RECORDS];
    int recordCount = 0;
    
    // Sample data input
    strcpy(records[recordCount].name, "John Doe");
    records[recordCount].id = 3;
    records[recordCount].score = 85.5;
    recordCount++;

    strcpy(records[recordCount].name, "Jane Smith");
    records[recordCount].id = 1;
    records[recordCount].score = 92.0;
    recordCount++;

    strcpy(records[recordCount].name, "Peter Parker");
    records[recordCount].id = 2;
    records[recordCount].score = 75.0;
    recordCount++;

    // Create index
    createIndex(records, indexArray, recordCount);

    printf("=== Record Search System ===\n");
    int searchId;
    while (1) {
        printf("Enter ID to search for (0 to exit): ");
        scanf("%d", &searchId);
        if (searchId == 0) {
            break;
        }

        Record *result = searchById(indexArray, records, recordCount, searchId);
        displayRecord(result);
    }

    return 0;
}