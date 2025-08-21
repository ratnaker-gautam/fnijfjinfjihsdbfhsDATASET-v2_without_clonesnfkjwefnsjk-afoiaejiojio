//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    int id;
    char name[32];
    int age;
    char address[64];
} record;

// Define the database
record database[MAX_RECORDS];

// Define the current number of records in the database
int num_records = 0;

// Function to add a record to the database
void add_record(int id, char *name, int age, char *address) {
    // Check if the database is full
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full\n");
        return;
    }

    // Add the record to the database
    database[num_records].id = id;
    strcpy(database[num_records].name, name);
    database[num_records].age = age;
    strcpy(database[num_records].address, address);

    // Increment the number of records in the database
    num_records++;
}

// Function to print the database
void print_database() {
    // Print the header
    printf("%-5s %-20s %-5s %-20s\n", "ID", "Name", "Age", "Address");

    // Print the records
    for (int i = 0; i < num_records; i++) {
        printf("%-5d %-20s %-5d %-20s\n", database[i].id, database[i].name, database[i].age, database[i].address);
    }
}

// Function to search for a record by ID
record *search_record(int id) {
    // Iterate over the records
    for (int i = 0; i < num_records; i++) {
        // If the ID matches, return the record
        if (database[i].id == id) {
            return &database[i];
        }
    }

    // If the ID was not found, return NULL
    return NULL;
}

// Function to delete a record by ID
void delete_record(int id) {
    // Find the record by ID
    record *record = search_record(id);

    // If the record was not found, print an error message
    if (record == NULL) {
        printf("Error: Record not found\n");
        return;
    }

    // Move the records after the deleted record down one position
    for (int i = record - database; i < num_records - 1; i++) {
        database[i] = database[i + 1];
    }

    // Decrement the number of records in the database
    num_records--;
}

// Main function
int main() {
    // Add some records to the database
    add_record(1, "John Doe", 30, "123 Main Street");
    add_record(2, "Jane Doe", 25, "456 Elm Street");
    add_record(3, "John Smith", 40, "789 Oak Street");

    // Print the database
    printf("Database:\n");
    print_database();

    // Search for a record by ID
    record *record = search_record(2);

    // If the record was found, print it
    if (record != NULL) {
        printf("Record found:\n");
        printf("%-5d %-20s %-5d %-20s\n", record->id, record->name, record->age, record->address);
    } else {
        printf("Error: Record not found\n");
    }

    // Delete a record by ID
    delete_record(3);

    // Print the database
    printf("Database after deletion:\n");
    print_database();

    return 0;
}