//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    int id;
    char name[50];
    char address[100];
} Record;

// Define the database
Record database[MAX_RECORDS];
int numRecords = 0;

// Function to add a record
void addRecord(Record record) {
    if (numRecords >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    database[numRecords++] = record;
}

// Function to search for a record by ID
Record* searchById(int id) {
    for (int i = 0; i < numRecords; i++) {
        if (database[i].id == id) {
            return &database[i];
        }
    }
    return NULL;
}

// Function to print all records
void printRecords() {
    printf("ID\tName\tAddress\n");
    for (int i = 0; i < numRecords; i++) {
        printf("%d\t%s\t%s\n", database[i].id, database[i].name, database[i].address);
    }
}

int main() {
    // Add some records
    addRecord((Record){1, "John Doe", "123 Main St."});
    addRecord((Record){2, "Jane Doe", "456 Elm St."});
    addRecord((Record){3, "Bob Smith", "789 Oak St."});

    // Print all records
    printRecords();

    // Search for a record by ID
    Record* foundRecord = searchById(2);
    if (foundRecord!= NULL) {
        printf("Found record with ID %d:\n", foundRecord->id);
        printf("Name: %s\n", foundRecord->name);
        printf("Address: %s\n", foundRecord->address);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}