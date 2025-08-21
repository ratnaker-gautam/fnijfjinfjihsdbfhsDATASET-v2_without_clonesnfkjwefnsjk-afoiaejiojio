//Falcon-180B DATASET v1.0 Category: Database querying ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    char name[50];
    int age;
    char occupation[50];
} Record;

// Define the database
Record database[MAX_RECORDS];

// Define the number of records in the database
int numRecords = 0;

// Function to add a record to the database
void addRecord(char* name, int age, char* occupation) {
    // Check if there is space in the database
    if (numRecords >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Add the record to the database
    strcpy(database[numRecords].name, name);
    database[numRecords].age = age;
    strcpy(database[numRecords].occupation, occupation);

    // Increment the number of records in the database
    numRecords++;
}

// Function to search for a record in the database
int searchRecord(char* name) {
    // Search the database for the record
    for (int i = 0; i < numRecords; i++) {
        if (strcmp(database[i].name, name) == 0) {
            // Record found, return the index
            return i;
        }
    }

    // Record not found, return -1
    return -1;
}

// Function to print a record from the database
void printRecord(int index) {
    // Check if the index is valid
    if (index >= 0 && index < numRecords) {
        printf("Name: %s\nAge: %d\nOccupation: %s\n", database[index].name, database[index].age, database[index].occupation);
    } else {
        printf("Error: Invalid record index.\n");
    }
}

// Function to print all records in the database
void printAllRecords() {
    // Loop through each record in the database
    for (int i = 0; i < numRecords; i++) {
        // Print the record
        printRecord(i);
    }
}

// Main function
int main() {
    // Initialize the database
    addRecord("John", 25, "Survivor");
    addRecord("Sarah", 30, "Scavenger");
    addRecord("Jake", 40, "Hunter");

    // Print all records in the database
    printf("All records:\n");
    printAllRecords();

    // Search for a record in the database
    int index = searchRecord("Sarah");

    // Print the record if found
    if (index >= 0) {
        printf("\nRecord found:\n");
        printRecord(index);
    } else {
        printf("\nRecord not found.\n");
    }

    return 0;
}