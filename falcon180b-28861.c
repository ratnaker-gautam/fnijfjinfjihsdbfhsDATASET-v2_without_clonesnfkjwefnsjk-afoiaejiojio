//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the data structure for each record in the database
typedef struct {
    char record[MAX_RECORD_LENGTH];
    int index;
} Record;

// Define the data structure for the database
typedef struct {
    Record records[MAX_RECORDS];
    int numRecords;
} Database;

// Function to initialize the database
void initDatabase(Database* db) {
    db->numRecords = 0;
}

// Function to add a record to the database
void addRecord(Database* db, char* newRecord) {
    if (db->numRecords >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    Record* newRecordPtr = &db->records[db->numRecords];
    strcpy(newRecordPtr->record, newRecord);
    newRecordPtr->index = db->numRecords;

    db->numRecords++;
}

// Function to search for a record in the database by its index
Record* searchByIndex(Database* db, int index) {
    for (int i = 0; i < db->numRecords; i++) {
        if (db->records[i].index == index) {
            return &db->records[i];
        }
    }

    return NULL;
}

// Function to search for a record in the database by its contents
Record* searchByContents(Database* db, char* searchString) {
    for (int i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].record, searchString) == 0) {
            return &db->records[i];
        }
    }

    return NULL;
}

// Function to display all records in the database
void displayRecords(Database* db) {
    for (int i = 0; i < db->numRecords; i++) {
        printf("Record %d: %s\n", db->records[i].index, db->records[i].record);
    }
}

// Main function
int main() {
    Database db;
    initDatabase(&db);

    addRecord(&db, "Hello, world!");
    addRecord(&db, "This is a test.");

    Record* foundRecord = searchByIndex(&db, 0);
    if (foundRecord!= NULL) {
        printf("Found record by index: %s\n", foundRecord->record);
    }

    Record* searchResult = searchByContents(&db, "test");
    if (searchResult!= NULL) {
        printf("Found record by contents: %s\n", searchResult->record);
    }

    displayRecords(&db);

    return 0;
}