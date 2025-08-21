//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database.
#define MAX_RECORDS 100

// Define the maximum length of a record.
#define MAX_RECORD_LENGTH 100

// Define the structure of a record.
typedef struct {
    int id;
    char name[MAX_RECORD_LENGTH];
    char address[MAX_RECORD_LENGTH];
    char phone[MAX_RECORD_LENGTH];
} record;

// Define the database.
record database[MAX_RECORDS];

// Define the current number of records in the database.
int num_records = 0;

// Function to add a record to the database.
void add_record(int id, char *name, char *address, char *phone) {
    // Check if the database is full.
    if (num_records == MAX_RECORDS) {
        printf("Error: The database is full.\n");
        return;
    }

    // Get the next available record.
    record *record = &database[num_records];

    // Set the record's fields.
    record->id = id;
    strcpy(record->name, name);
    strcpy(record->address, address);
    strcpy(record->phone, phone);

    // Increment the number of records in the database.
    num_records++;
}

// Function to find a record in the database.
record *find_record(int id) {
    // Iterate over the records in the database.
    for (int i = 0; i < num_records; i++) {
        // Check if the record's ID matches the given ID.
        if (database[i].id == id) {
            // Return the record.
            return &database[i];
        }
    }

    // Return NULL if the record was not found.
    return NULL;
}

// Function to delete a record from the database.
void delete_record(int id) {
    // Find the record in the database.
    record *record = find_record(id);

    // Check if the record was found.
    if (record == NULL) {
        printf("Error: The record was not found.\n");
        return;
    }

    // Move the records after the deleted record up one position.
    for (int i = record - database; i < num_records - 1; i++) {
        database[i] = database[i + 1];
    }

    // Decrement the number of records in the database.
    num_records--;
}

// Function to print the database.
void print_database() {
    // Iterate over the records in the database.
    for (int i = 0; i < num_records; i++) {
        // Print the record's fields.
        printf("Record %d:\n", database[i].id);
        printf("Name: %s\n", database[i].name);
        printf("Address: %s\n", database[i].address);
        printf("Phone: %s\n", database[i].phone);
        printf("\n");
    }
}

// Main function.
int main() {
    // Add some records to the database.
    add_record(1, "John Doe", "123 Main Street", "555-1212");
    add_record(2, "Jane Doe", "456 Elm Street", "555-1213");
    add_record(3, "John Smith", "789 Oak Street", "555-1214");

    // Find a record in the database.
    record *record = find_record(2);

    // Print the record's fields.
    printf("Record %d:\n", record->id);
    printf("Name: %s\n", record->name);
    printf("Address: %s\n", record->address);
    printf("Phone: %s\n", record->phone);
    printf("\n");

    // Delete a record from the database.
    delete_record(3);

    // Print the database.
    print_database();

    return 0;
}