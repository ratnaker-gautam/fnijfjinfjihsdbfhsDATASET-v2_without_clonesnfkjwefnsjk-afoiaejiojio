//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    int id;
    char name[50];
    int age;
} record;

// Define the database
record database[MAX_RECORDS];

// Define the current number of records in the database
int num_records = 0;

// Function to add a record to the database
void add_record(int id, char *name, int age) {
    // Check if the database is full
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full\n");
        return;
    }

    // Add the record to the database
    database[num_records].id = id;
    strcpy(database[num_records].name, name);
    database[num_records].age = age;

    // Increment the number of records in the database
    num_records++;
}

// Function to print the database
void print_database() {
    // Print the header
    printf("ID\tName\tAge\n");

    // Print each record in the database
    for (int i = 0; i < num_records; i++) {
        printf("%d\t%s\t%d\n", database[i].id, database[i].name, database[i].age);
    }
}

// Function to search for a record in the database by ID
record *search_record_by_id(int id) {
    // Iterate over the records in the database
    for (int i = 0; i < num_records; i++) {
        // Check if the record's ID matches the given ID
        if (database[i].id == id) {
            // Return the record
            return &database[i];
        }
    }

    // Return NULL if the record was not found
    return NULL;
}

// Function to delete a record from the database by ID
void delete_record_by_id(int id) {
    // Find the record in the database
    record *record = search_record_by_id(id);

    // Check if the record was found
    if (record == NULL) {
        printf("Error: Record not found\n");
        return;
    }

    // Delete the record from the database
    for (int i = record - database; i < num_records - 1; i++) {
        database[i] = database[i + 1];
    }

    // Decrement the number of records in the database
    num_records--;
}

// Function to update a record in the database
void update_record(int id, char *name, int age) {
    // Find the record in the database
    record *record = search_record_by_id(id);

    // Check if the record was found
    if (record == NULL) {
        printf("Error: Record not found\n");
        return;
    }

    // Update the record
    strcpy(record->name, name);
    record->age = age;
}

// Main function
int main() {
    // Add some records to the database
    add_record(1, "John Doe", 20);
    add_record(2, "Jane Doe", 25);
    add_record(3, "John Smith", 30);

    // Print the database
    printf("Initial database:\n");
    print_database();

    // Search for a record by ID
    record *record = search_record_by_id(2);

    // Check if the record was found
    if (record == NULL) {
        printf("Error: Record not found\n");
        return 1;
    }

    // Print the record
    printf("Found record:\n");
    printf("%d\t%s\t%d\n", record->id, record->name, record->age);

    // Delete the record
    delete_record_by_id(2);

    // Print the database
    printf("Database after deleting record 2:\n");
    print_database();

    // Update a record
    update_record(1, "John Smith", 35);

    // Print the database
    printf("Database after updating record 1:\n");
    print_database();

    return 0;
}