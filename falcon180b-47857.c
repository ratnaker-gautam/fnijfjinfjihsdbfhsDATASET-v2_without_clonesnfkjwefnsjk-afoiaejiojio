//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    char name[50];
    int age;
    float salary;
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
void addRecord(Database* db, Record* rec) {
    if (db->numRecords >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    memcpy(&db->records[db->numRecords], rec, sizeof(Record));
    db->numRecords++;
}

// Function to search for a record in the database by name
int searchRecord(Database* db, char* name) {
    for (int i = 0; i < db->numRecords; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display the details of a record in the database
void displayRecord(Record* rec) {
    printf("Name: %s\n", rec->name);
    printf("Age: %d\n", rec->age);
    printf("Salary: $%.2f\n", rec->salary);
}

// Function to display all the records in the database
void displayDatabase(Database* db) {
    for (int i = 0; i < db->numRecords; i++) {
        displayRecord(&db->records[i]);
    }
}

int main() {
    Database db;
    initDatabase(&db);

    // Add some records to the database
    Record rec1 = {"John Doe", 25, 50000};
    Record rec2 = {"Jane Smith", 30, 60000};
    Record rec3 = {"Bob Johnson", 40, 70000};
    addRecord(&db, &rec1);
    addRecord(&db, &rec2);
    addRecord(&db, &rec3);

    // Display all the records in the database
    displayDatabase(&db);

    // Search for a record in the database
    int index = searchRecord(&db, "Jane Smith");
    if (index!= -1) {
        displayRecord(&db.records[index]);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}