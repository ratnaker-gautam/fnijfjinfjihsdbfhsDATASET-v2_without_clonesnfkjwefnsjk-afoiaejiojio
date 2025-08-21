//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    int id;
    char name[50];
    char email[50];
    char phone[20];
} record;

// Define the database as an array of records
record database[MAX_RECORDS];

// Initialize the database with some sample data
void initialize_database() {
    // Create some sample records
    record record1 = {1, "John Doe", "john.doe@example.com", "555-123-4567"};
    record record2 = {2, "Jane Smith", "jane.smith@example.com", "555-234-5678"};
    record record3 = {3, "Peter Jones", "peter.jones@example.com", "555-345-6789"};

    // Add the sample records to the database
    database[0] = record1;
    database[1] = record2;
    database[2] = record3;
}

// Print the database to the console
void print_database() {
    // Iterate over the records in the database
    for (int i = 0; i < MAX_RECORDS; i++) {
        // Print the record's data
        printf("%d %s %s %s\n", database[i].id, database[i].name, database[i].email, database[i].phone);
    }
}

// Add a new record to the database
void add_record(record new_record) {
    // Find the first empty slot in the database
    int i = 0;
    while (database[i].id != 0) {
        i++;
    }

    // Add the new record to the database
    database[i] = new_record;
}

// Delete a record from the database
void delete_record(int id) {
    // Find the record with the specified ID
    int i = 0;
    while (database[i].id != id) {
        i++;
    }

    // Delete the record from the database
    database[i].id = 0;
}

// Update a record in the database
void update_record(record updated_record) {
    // Find the record with the specified ID
    int i = 0;
    while (database[i].id != updated_record.id) {
        i++;
    }

    // Update the record in the database
    database[i] = updated_record;
}

// Search the database for a record with a specific name
record* search_record(char* name) {
    // Iterate over the records in the database
    for (int i = 0; i < MAX_RECORDS; i++) {
        // Check if the record's name matches the specified name
        if (strcmp(database[i].name, name) == 0) {
            // Return the record if a match is found
            return &database[i];
        }
    }

    // Return NULL if no match is found
    return NULL;
}

// Main function
int main() {
    // Initialize the database
    initialize_database();

    // Print the database to the console
    printf("Initial database:\n");
    print_database();

    // Add a new record to the database
    record new_record = {4, "Mary Johnson", "mary.johnson@example.com", "555-456-7890"};
    add_record(new_record);

    // Print the database to the console
    printf("\nDatabase after adding a new record:\n");
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Print the database to the console
    printf("\nDatabase after deleting a record:\n");
    print_database();

    // Update a record in the database
    record updated_record = {1, "John Doe", "john.doe@example.net", "555-987-6543"};
    update_record(updated_record);

    // Print the database to the console
    printf("\nDatabase after updating a record:\n");
    print_database();

    // Search the database for a record with a specific name
    record* found_record = search_record("Peter Jones");

    // Print the found record
    if (found_record != NULL) {
        printf("\nFound record:\n");
        printf("%d %s %s %s\n", found_record->id, found_record->name, found_record->email, found_record->phone);
    } else {
        printf("\nNo record found with the specified name.\n");
    }

    return 0;
}