//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the structure of a record
typedef struct {
    int id;
    char name[MAX_RECORD_LENGTH];
    char address[MAX_RECORD_LENGTH];
    char phone[MAX_RECORD_LENGTH];
} record;

// Define the database
record database[MAX_RECORDS];

// Define the current number of records in the database
int num_records = 0;

// Function to add a record to the database
void add_record(int id, char *name, char *address, char *phone) {
    // Check if the database is full
    if (num_records == MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Get the next available record
    record *record = &database[num_records++];

    // Set the record's fields
    record->id = id;
    strcpy(record->name, name);
    strcpy(record->address, address);
    strcpy(record->phone, phone);
}

// Function to delete a record from the database
void delete_record(int id) {
    // Find the record with the specified ID
    for (int i = 0; i < num_records; i++) {
        if (database[i].id == id) {
            // Shift the records down to fill the gap
            for (int j = i + 1; j < num_records; j++) {
                database[j - 1] = database[j];
            }

            // Decrement the number of records
            num_records--;

            // Return
            return;
        }
    }

    // Print an error message if the record was not found
    printf("Error: Record not found.\n");
}

// Function to print the database
void print_database() {
    // Print the header
    printf("ID\tName\t\tAddress\t\tPhone\n");

    // Print the records
    for (int i = 0; i < num_records; i++) {
        printf("%d\t%s\t\t%s\t\t%s\n", database[i].id, database[i].name, database[i].address, database[i].phone);
    }
}

// Main function
int main() {
    // Add some records to the database
    add_record(1, "John Doe", "123 Main Street", "555-1212");
    add_record(2, "Jane Doe", "456 Elm Street", "555-1213");
    add_record(3, "John Smith", "789 Oak Street", "555-1214");

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Print the database again
    print_database();

    return 0;
}