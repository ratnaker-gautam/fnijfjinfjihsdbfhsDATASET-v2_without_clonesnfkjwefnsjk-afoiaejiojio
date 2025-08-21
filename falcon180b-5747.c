//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of our database records
typedef struct {
    int id;
    char name[50];
    char address[100];
    int phone;
} Record;

// Define the structure of our database
typedef struct {
    int numRecords;
    Record records[100];
} Database;

// Function to initialize an empty database
void initDatabase(Database* db) {
    db->numRecords = 0;
}

// Function to add a record to the database
void addRecord(Database* db, Record rec) {
    if (db->numRecords >= 100) {
        printf("Error: Database is full.\n");
        return;
    }
    db->records[db->numRecords++] = rec;
}

// Function to search for a record by ID
Record* searchRecordById(Database* db, int id) {
    for (int i = 0; i < db->numRecords; i++) {
        if (db->records[i].id == id) {
            return &db->records[i];
        }
    }
    return NULL;
}

// Function to display all records in the database
void displayRecords(Database* db) {
    printf("ID\tName\tAddress\tPhone\n");
    for (int i = 0; i < db->numRecords; i++) {
        printf("%d\t%s\t%s\t%d\n", db->records[i].id, db->records[i].name, db->records[i].address, db->records[i].phone);
    }
}

int main() {
    // Initialize an empty database
    Database db;
    initDatabase(&db);

    // Add some records to the database
    Record rec1 = {1, "John Doe", "123 Main St.", 5551234};
    Record rec2 = {2, "Jane Smith", "456 Elm St.", 5555678};
    addRecord(&db, rec1);
    addRecord(&db, rec2);

    // Display all records in the database
    displayRecords(&db);

    // Search for a record by ID
    Record* foundRec = searchRecordById(&db, 1);
    if (foundRec!= NULL) {
        printf("Found record with ID %d:\n", foundRec->id);
        printf("Name: %s\n", foundRec->name);
        printf("Address: %s\n", foundRec->address);
        printf("Phone: %d\n", foundRec->phone);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}