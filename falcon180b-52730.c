//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_KEY_LENGTH 100
#define MAX_RECORD_LENGTH 1000

// Struct to hold a record in the database
typedef struct {
    char key[MAX_KEY_LENGTH];
    char record[MAX_RECORD_LENGTH];
} Record;

// Struct to hold an index in the database
typedef struct {
    Record records[MAX_RECORD_LENGTH];
    int numRecords;
} Index;

// Function to initialize an index
void initIndex(Index* index) {
    index->numRecords = 0;
}

// Function to add a record to the database and index it
void addRecord(Index* index, char* key, char* record) {
    Record newRecord;
    strcpy(newRecord.key, key);
    strcpy(newRecord.record, record);
    index->records[index->numRecords++] = newRecord;
}

// Function to search the index for a record with a given key
Record* searchIndex(Index* index, char* key) {
    int i;
    for (i = 0; i < index->numRecords; i++) {
        if (strcmp(index->records[i].key, key) == 0) {
            return &(index->records[i]);
        }
    }
    return NULL;
}

// Function to print a record
void printRecord(Record* record) {
    printf("Key: %s\n", record->key);
    printf("Record: %s\n", record->record);
}

// Main function to test the indexing system
int main() {
    Index index;
    initIndex(&index);
    addRecord(&index, "John Doe", "123 Main St.");
    addRecord(&index, "Jane Doe", "456 Elm St.");
    Record* record = searchIndex(&index, "John Doe");
    if (record!= NULL) {
        printRecord(record);
    }
    return 0;
}