//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the structure of a record
typedef struct record {
    int id;
    char name[MAX_RECORD_LENGTH];
    char address[MAX_RECORD_LENGTH];
    char phone[MAX_RECORD_LENGTH];
} record;

// Define the database as an array of records
record database[MAX_RECORDS];

// Define the current number of records in the database
int num_records = 0;

// Function to add a record to the database
void add_record(record *record) {
    // Check if the database is full
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Add the record to the database
    database[num_records] = *record;
    num_records++;
}

// Function to delete a record from the database
void delete_record(int id) {
    // Find the record to delete
    int i;
    for (i = 0; i < num_records; i++) {
        if (database[i].id == id) {
            break;
        }
    }

    // Check if the record was found
    if (i == num_records) {
        printf("Error: Record not found.\n");
        return;
    }

    // Delete the record
    for (; i < num_records - 1; i++) {
        database[i] = database[i + 1];
    }
    num_records--;
}

// Function to print the database
void print_database() {
    // Print the header
    printf("ID\tName\tAddress\tPhone\n");

    // Print the records
    int i;
    for (i = 0; i < num_records; i++) {
        printf("%d\t%s\t%s\t%s\n", database[i].id, database[i].name, database[i].address, database[i].phone);
    }
}

// Main function
int main() {
    // Create a new record
    record record1;
    record1.id = 1;
    strcpy(record1.name, "John Doe");
    strcpy(record1.address, "123 Main Street");
    strcpy(record1.phone, "555-1212");

    // Add the record to the database
    add_record(&record1);

    // Create a new record
    record record2;
    record2.id = 2;
    strcpy(record2.name, "Jane Doe");
    strcpy(record2.address, "456 Elm Street");
    strcpy(record2.phone, "555-1213");

    // Add the record to the database
    add_record(&record2);

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(1);

    // Print the database again to the screen.
    print_database();

    // Return 0 to indicate success
    return 0;
}