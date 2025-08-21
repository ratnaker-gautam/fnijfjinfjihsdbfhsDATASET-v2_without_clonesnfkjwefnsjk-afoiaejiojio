//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: energetic
// Database Indexing System Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a record in the database
typedef struct {
    char name[20];
    int age;
    char email[30];
} Record;

// Function to add a new record to the database
void addRecord(Record* records, int* numRecords, Record newRecord) {
    // Check if the database is full
    if (*numRecords == 100) {
        printf("Database is full. Cannot add more records.\n");
        return;
    }

    // Add the new record to the database
    records[*numRecords] = newRecord;
    (*numRecords)++;
}

// Function to search for a record in the database
Record* searchRecord(Record* records, int numRecords, char* searchName) {
    // Loop through the records and search for a match
    for (int i = 0; i < numRecords; i++) {
        if (strcmp(records[i].name, searchName) == 0) {
            return &records[i];
        }
    }

    // If no match is found, return NULL
    return NULL;
}

// Function to display all records in the database
void displayAllRecords(Record* records, int numRecords) {
    // Loop through the records and display each one
    for (int i = 0; i < numRecords; i++) {
        printf("%s, %d, %s\n", records[i].name, records[i].age, records[i].email);
    }
}

int main() {
    // Initialize the database
    Record records[100];
    int numRecords = 0;

    // Add some records to the database
    addRecord(records, &numRecords, (Record){"John", 25, "john@example.com"});
    addRecord(records, &numRecords, (Record){"Jane", 30, "jane@example.com"});
    addRecord(records, &numRecords, (Record){"Bob", 40, "bob@example.com"});

    // Search for a record in the database
    Record* record = searchRecord(records, numRecords, "Jane");
    if (record != NULL) {
        printf("Found record: %s, %d, %s\n", record->name, record->age, record->email);
    } else {
        printf("Record not found.\n");
    }

    // Display all records in the database
    displayAllRecords(records, numRecords);

    return 0;
}