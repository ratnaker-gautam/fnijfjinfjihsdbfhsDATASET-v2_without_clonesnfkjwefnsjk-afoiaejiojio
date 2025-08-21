//Falcon2-11B DATASET v1.0 Category: Database Indexing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the size of the database table
#define DATABASE_SIZE 1000

// Define the structure for each record in the database table
struct Record {
    char name[100];
    int age;
};

// Function to add a new record to the database table
void addRecord(struct Record *table, int id) {
    table[id].name[0] = '\0'; // Clear the name field
    table[id].age = 0; // Set the age field to 0

    // Print the newly added record
    printf("Record %d: %s, Age: %d\n", id, table[id].name, table[id].age);
}

// Function to search for a record in the database table by name
struct Record *searchRecord(struct Record *table, char *name) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(table[i].name, name) == 0) {
            return &table[i]; // Return the address of the matching record
        }
    }
    return NULL; // No matching record found
}

// Function to print all the records in the database table
void printRecords(struct Record *table, int numRecords) {
    int i;
    for (i = 0; i < numRecords; i++) {
        printf("Record %d: %s, Age: %d\n", i, table[i].name, table[i].age);
    }
}

// Function to delete a record from the database table
void deleteRecord(struct Record *table, int id) {
    for (int i = id; i < DATABASE_SIZE - 1; i++) {
        table[i] = table[i + 1];
    }
    table[DATABASE_SIZE - 1].name[0] = '\0'; // Clear the name field
    table[DATABASE_SIZE - 1].age = 0; // Set the age field to 0

    // Print the deleted record
    printf("Record %d deleted: %s, Age: %d\n", id, table[id].name, table[id].age);
}

// Main function
int main() {
    // Create the database table
    struct Record table[DATABASE_SIZE];

    // Add some records to the database table
    addRecord(table, 0);
    addRecord(table, 1);
    addRecord(table, 2);
    addRecord(table, 3);
    addRecord(table, 4);

    // Search for a record in the database table by name
    struct Record *result = searchRecord(table, "John");
    if (result!= NULL) {
        printf("Record found: %s, Age: %d\n", result->name, result->age);
    } else {
        printf("Record not found\n");
    }

    // Print all the records in the database table
    printRecords(table, DATABASE_SIZE);

    // Delete a record from the database table
    deleteRecord(table, 0);

    // Print all the records in the database table again
    printRecords(table, DATABASE_SIZE);

    return 0;
}