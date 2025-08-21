//Falcon-180B DATASET v1.0 Category: Database querying ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    int id;
    char name[50];
    char address[100];
    int phone;
} Record;

// Declare the global variables for the database
Record database[MAX_RECORDS];
int numRecords;

// Function to initialize the database
void initDatabase() {
    // Initialize the database with default values
    numRecords = 0;
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = -1;
        strcpy(database[i].name, "");
        strcpy(database[i].address, "");
        database[i].phone = -1;
    }
}

// Function to add a record to the database
void addRecord(int id, char* name, char* address, int phone) {
    // Check if there is space in the database
    if (numRecords >= MAX_RECORDS) {
        printf("Error: Database is full\n");
        return;
    }
    // Add the new record to the database
    database[numRecords].id = id;
    strcpy(database[numRecords].name, name);
    strcpy(database[numRecords].address, address);
    database[numRecords].phone = phone;
    numRecords++;
}

// Function to delete a record from the database
void deleteRecord(int id) {
    // Search for the record with the given ID
    int index = -1;
    for (int i = 0; i < numRecords; i++) {
        if (database[i].id == id) {
            index = i;
            break;
        }
    }
    // Delete the record if it was found
    if (index!= -1) {
        for (int i = index; i < numRecords - 1; i++) {
            database[i] = database[i + 1];
        }
        numRecords--;
    } else {
        printf("Error: Record not found\n");
    }
}

// Function to search for a record in the database
void searchRecord(int id) {
    // Search for the record with the given ID
    int index = -1;
    for (int i = 0; i < numRecords; i++) {
        if (database[i].id == id) {
            index = i;
            break;
        }
    }
    // Print the record if it was found
    if (index!= -1) {
        printf("ID: %d\nName: %s\nAddress: %s\nPhone: %d\n", database[index].id, database[index].name, database[index].address, database[index].phone);
    } else {
        printf("Error: Record not found\n");
    }
}

// Function to print all records in the database
void printDatabase() {
    for (int i = 0; i < numRecords; i++) {
        printf("ID: %d\nName: %s\nAddress: %s\nPhone: %d\n", database[i].id, database[i].name, database[i].address, database[i].phone);
    }
}

// Main function
int main() {
    // Initialize the database
    initDatabase();
    // Add some records to the database
    addRecord(1, "John Doe", "123 Main St.", 5551234);
    addRecord(2, "Jane Smith", "456 Maple Ave.", 5555678);
    // Print all records in the database
    printDatabase();
    // Search for a record in the database
    searchRecord(1);
    // Delete a record from the database
    deleteRecord(2);
    // Print all records in the database again
    printDatabase();
    return 0;
}