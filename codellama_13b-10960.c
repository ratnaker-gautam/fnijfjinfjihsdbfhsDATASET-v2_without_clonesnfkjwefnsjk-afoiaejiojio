//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: minimalist
// Database Indexing System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a record in the database
typedef struct {
    int id;
    char name[50];
    char email[50];
} Record;

// Function to add a record to the database
void addRecord(Record *records, int *numRecords, Record *newRecord) {
    // Check if the database is full
    if (*numRecords == 100) {
        printf("Database is full.\n");
        return;
    }

    // Add the new record to the database
    records[*numRecords] = *newRecord;
    (*numRecords)++;
}

// Function to search for a record in the database
Record *searchRecord(Record *records, int numRecords, int id) {
    // Loop through the records and find the matching id
    for (int i = 0; i < numRecords; i++) {
        if (records[i].id == id) {
            return &records[i];
        }
    }

    // If the record is not found, return NULL
    return NULL;
}

// Function to update a record in the database
void updateRecord(Record *records, int numRecords, int id, char *name, char *email) {
    // Find the record to update
    Record *record = searchRecord(records, numRecords, id);

    // Check if the record exists
    if (record == NULL) {
        printf("Record not found.\n");
        return;
    }

    // Update the record
    strcpy(record->name, name);
    strcpy(record->email, email);
}

// Function to delete a record from the database
void deleteRecord(Record *records, int *numRecords, int id) {
    // Find the record to delete
    Record *record = searchRecord(records, *numRecords, id);

    // Check if the record exists
    if (record == NULL) {
        printf("Record not found.\n");
        return;
    }

    // Shift the remaining records to fill the gap
    for (int i = record - records; i < *numRecords - 1; i++) {
        records[i] = records[i + 1];
    }

    // Decrement the number of records
    (*numRecords)--;
}

int main() {
    // Create an array of 100 records
    Record records[100];
    int numRecords = 0;

    // Add a record to the database
    Record newRecord = {1, "John", "john@example.com"};
    addRecord(records, &numRecords, &newRecord);

    // Search for a record in the database
    Record *foundRecord = searchRecord(records, numRecords, 1);
    printf("Found record: %s\n", foundRecord->name);

    // Update a record in the database
    updateRecord(records, numRecords, 1, "Jane", "jane@example.com");

    // Delete a record from the database
    deleteRecord(records, &numRecords, 1);

    return 0;
}