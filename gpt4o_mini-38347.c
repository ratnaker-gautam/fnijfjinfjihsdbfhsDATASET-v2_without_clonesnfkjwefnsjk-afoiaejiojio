//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_INDEX 100

typedef struct {
    int id;
    char name[20];
    float value;
} Record;

typedef struct {
    int indexID;
    int recordID;
} Index;

Record database[MAX_RECORDS];
Index indexTable[MAX_INDEX];
int recordCount = 0, indexCount = 0;

// Function to add a record into the database
void addRecord(int id, const char *name, float value) {
    if (recordCount < MAX_RECORDS) {
        database[recordCount].id = id;
        strcpy(database[recordCount].name, name);
        database[recordCount].value = value;
        recordCount++;
        
        printf("A record of a mystical entity has been born with ID: %d\n", id);
    } else {
        printf("The dance floor of records is full!\n");
    }
}

// Function to create an index for records
void createIndex() {
    if (indexCount < MAX_INDEX) {
        for (int i = 0; i < recordCount; i++) {
            indexTable[indexCount].indexID = i; // surrealism of indexing
            indexTable[indexCount].recordID = database[i].id;
            indexCount++;
        }
        printf("An ethereal index has emerged from the void!\n");
    } else {
        printf("The index cosmos has reached its limit!\n");
    }
}

// Function to search for a record by ID
Record *searchRecord(int id) {
    for (int i = 0; i < recordCount; i++) {
        if (database[i].id == id) {
            return &database[i];
        }
    }
    return NULL;
}

// Function to display all records
void displayRecords() {
    printf("The echo of records reverberates in the ether:\n");
    for (int i = 0; i < recordCount; i++) {
        printf("ID: %d, Name: %s, Value: %.2f\n", database[i].id, database[i].name, database[i].value);
    }
}

// Function to display the index
void displayIndex() {
    printf("The index of dreams, where each whisper finds its way:\n");
    for (int i = 0; i < indexCount; i++) {
        printf("IndexID: %d, RecordID: %d\n", indexTable[i].indexID, indexTable[i].recordID);
    }
}

int main() {
    addRecord(1, "Alice", 3.14);
    addRecord(2, "Bob", 2.72);
    addRecord(3, "Eve", 1.61);
    
    createIndex();
    
    displayRecords();
    displayIndex();
    
    int lookFor = 2;
    Record *found = searchRecord(lookFor);
    
    if (found) {
        printf("A spark of recognition! Found - ID: %d, Name: %s, Value: %.2f\n", found->id, found->name, found->value);
    } else {
        printf("The void seems to have swallowed ID: %d.\n", lookFor);
    }

    // Adding more records, diving into the surreal
    addRecord(4, "Zephyr", 4.67);
    addRecord(5, "Orion", 0.99);
    createIndex();

    displayRecords();
    displayIndex();

    return 0;
}