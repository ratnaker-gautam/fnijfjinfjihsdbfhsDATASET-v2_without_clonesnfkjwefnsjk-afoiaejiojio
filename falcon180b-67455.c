//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct to represent a record in our database
typedef struct {
    int id;
    char name[50];
    float salary;
} Record;

// Define a struct to represent our database
typedef struct {
    int numRecords;
    Record records[100];
} Database;

// Function to initialize an empty database
void initDatabase(Database* db) {
    db->numRecords = 0;
}

// Function to add a record to the database
void addRecord(Database* db, Record* rec) {
    db->records[db->numRecords++] = *rec;
}

// Function to search for a record by ID
Record* searchByID(Database* db, int id) {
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
        printf("ID: %d, Name: %s, Salary: %.2f\n", db->records[i].id, db->records[i].name, db->records[i].salary);
    }
}

int main() {
    Database db;
    initDatabase(&db);

    // Add some records to the database
    Record rec1 = {1, "John Doe", 50000.00};
    Record rec2 = {2, "Jane Smith", 60000.00};
    addRecord(&db, &rec1);
    addRecord(&db, &rec2);

    // Print all records in the database
    printf("All records:\n");
    printRecords(&db);

    // Search for a record by ID
    Record* foundRec = searchByID(&db, 1);
    if (foundRec!= NULL) {
        printf("Found record with ID 1:\n");
        printf("ID: %d, Name: %s, Salary: %.2f\n", foundRec->id, foundRec->name, foundRec->salary);
    } else {
        printf("No record found with ID 1.\n");
    }

    return 0;
}