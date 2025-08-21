//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of records
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    int id;
    char name[50];
    float score;
} Record;

// Define the structure of the database
typedef struct {
    Record records[MAX_RECORDS];
    int numRecords;
} Database;

// Function to initialize the database
void initDatabase(Database* db) {
    db->numRecords = 0;
}

// Function to add a record to the database
bool addRecord(Database* db, int id, char* name, float score) {
    if (db->numRecords >= MAX_RECORDS) {
        return false;
    }

    Record* record = &db->records[db->numRecords];
    record->id = id;
    strcpy(record->name, name);
    record->score = score;
    db->numRecords++;

    return true;
}

// Function to search for a record by ID
Record* searchRecordByID(Database* db, int id) {
    for (int i = 0; i < db->numRecords; i++) {
        if (db->records[i].id == id) {
            return &db->records[i];
        }
    }

    return NULL;
}

// Function to print all records in the database
void printRecords(Database* db) {
    for (int i = 0; i < db->numRecords; i++) {
        printf("ID: %d, Name: %s, Score: %.2f\n", db->records[i].id, db->records[i].name, db->records[i].score);
    }
}

int main() {
    // Initialize the database
    Database db;
    initDatabase(&db);

    // Add some records
    addRecord(&db, 1, "John Doe", 90.5);
    addRecord(&db, 2, "Jane Doe", 85.3);
    addRecord(&db, 3, "Bob Smith", 92.7);

    // Print all records
    printRecords(&db);

    // Search for a record by ID
    Record* record = searchRecordByID(&db, 2);
    if (record!= NULL) {
        printf("Found record with ID %d: %s, Score: %.2f\n", record->id, record->name, record->score);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}