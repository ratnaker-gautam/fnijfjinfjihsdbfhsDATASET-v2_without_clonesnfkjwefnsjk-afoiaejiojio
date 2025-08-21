//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LENGTH 50
#define INDEX_SIZE 100

typedef struct Record {
    int id;
    char name[NAME_LENGTH];
    struct Record *next; // Pointer to the next record
} Record;

typedef struct Index {
    int id;
    Record *record; // Pointer to the actual record
    struct Index *next; // Pointer to the next index
} Index;

Record *head = NULL; // Head of the record linked list
Index *indexList[INDEX_SIZE]; // Array of pointers for index

unsigned int hash(int id) {
    return id % INDEX_SIZE;
}

void initIndex() {
    for(int i = 0; i < INDEX_SIZE; i++) {
        indexList[i] = NULL;
    }
}

void insertRecord(int id, const char *name) {
    // Create a new record
    Record *newRecord = (Record *)malloc(sizeof(Record));
    newRecord->id = id;
    strncpy(newRecord->name, name, NAME_LENGTH);
    newRecord->next = head; // Link the new record to the previous head
    head = newRecord; // Update head to new record

    // Create an index for quick lookup
    Index *newIndex = (Index *)malloc(sizeof(Index));
    newIndex->id = id;
    newIndex->record = newRecord;
    newIndex->next = NULL;

    // Insert into index list
    unsigned int idx = hash(id);
    newIndex->next = indexList[idx];
    indexList[idx] = newIndex;
}

Record* searchRecord(int id) {
    unsigned int idx = hash(id);
    Index *currentIndex = indexList[idx];

    // Search through the index
    while (currentIndex != NULL) {
        if (currentIndex->id == id) {
            return currentIndex->record; // Return the record if found
        }
        currentIndex = currentIndex->next;
    }
    return NULL; // Return NULL if not found
}

void displayRecords() {
    Record *current = head;
    printf("Database Records:\n");
    while (current != NULL) {
        printf("ID: %d, Name: %s\n", current->id, current->name);
        current = current->next;
    }
}

void freeMemory() {
    // Free all records
    Record *current = head;
    while (current != NULL) {
        Record *temp = current;
        current = current->next;
        free(temp);
    }

    // Free index list
    for(int i = 0; i < INDEX_SIZE; i++) {
        Index *indexCurrent = indexList[i];
        while (indexCurrent != NULL) {
            Index *temp = indexCurrent;
            indexCurrent = indexCurrent->next;
            free(temp);
        }
    }
}

int main() {
    initIndex();

    insertRecord(1, "Alice Johnson");
    insertRecord(2, "Bob Smith");
    insertRecord(12, "Charlie Brown");
    insertRecord(4, "David Williams");

    displayRecords();

    int searchId = 2;
    Record *foundRecord = searchRecord(searchId);
    if (foundRecord) {
        printf("Found Record - ID: %d, Name: %s\n", foundRecord->id, foundRecord->name);
    } else {
        printf("Record with ID %d not found.\n", searchId);
    }

    freeMemory(); // Clean up memory
    return 0;
}