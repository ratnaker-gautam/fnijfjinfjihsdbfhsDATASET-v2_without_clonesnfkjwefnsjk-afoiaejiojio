//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 30
#define INDEX_SIZE 100

typedef struct {
    int id;
    char name[NAME_LENGTH];
} Record;

typedef struct {
    int id;
    int recordIndex;
} Index;

Record database[MAX_RECORDS]; // our main database
Index indexTable[INDEX_SIZE]; // our index table
int recordCount = 0; // how many records we have
int indexCount = 0; // how many indexes we have

void insertRecord(int id, const char* name) {
    if (recordCount >= MAX_RECORDS) {
        printf("Database is full!\n");
        return;
    }

    database[recordCount].id = id;
    strncpy(database[recordCount].name, name, NAME_LENGTH - 1);
    database[recordCount].name[NAME_LENGTH - 1] = '\0'; // ensure null-termination

    // Update the index table
    indexTable[indexCount].id = id;
    indexTable[indexCount].recordIndex = recordCount;
    indexCount++;

    recordCount++;
    printf("Record inserted: ID=%d, Name=%s\n", id, name);
}

int findRecordById(int id) {
    for (int i = 0; i < indexCount; i++) {
        if (indexTable[i].id == id) {
            return indexTable[i].recordIndex;
        }
    }
    return -1; // Record not found
}

void displayRecord(int index) {
    if (index >= 0 && index < recordCount) {
        printf("Record found: ID=%d, Name=%s\n", database[index].id, database[index].name);
    } else {
        printf("Record not found!\n");
    }
}

void displayAllRecords() {
    for (int i = 0; i < recordCount; i++) {
        printf("Record %d: ID=%d, Name=%s\n", i, database[i].id, database[i].name);
    }
}

void deleteRecord(int id) {
    int recordIndex = findRecordById(id);
    if (recordIndex == -1) {
        printf("Record with ID %d not found. Deletion failed.\n", id);
        return;
    }

    // Shift records to delete
    for (int i = recordIndex; i < recordCount - 1; i++) {
        database[i] = database[i + 1];
    }
    recordCount--;

    // Update index - deallocation is not handled for simplicity
    indexCount--;
    for (int i = 0; i < indexCount; i++) {
        if (indexTable[i].recordIndex >= recordIndex) {
            indexTable[i].recordIndex--;
        }
    }

    printf("Record with ID %d deleted successfully!\n", id);
}

int main() {
    insertRecord(1, "Alice");
    insertRecord(2, "Bob");
    insertRecord(3, "Charlie");
    insertRecord(4, "Diana");

    printf("\nDisplaying all records:\n");
    displayAllRecords();

    printf("\nSearching for record with ID 3:\n");
    int index = findRecordById(3);
    displayRecord(index);

    printf("\nDeleting record with ID 2:\n");
    deleteRecord(2);

    printf("\nAfter deletion, displaying all records:\n");
    displayAllRecords();

    printf("\nSearching for deleted record with ID 2:\n");
    index = findRecordById(2);
    displayRecord(index);

    return 0;
}