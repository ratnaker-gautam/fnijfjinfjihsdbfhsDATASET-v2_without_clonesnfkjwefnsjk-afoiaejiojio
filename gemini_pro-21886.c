//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database.
#define MAX_RECORDS 100

// Define the structure of a record in the database.
typedef struct {
    int id;
    char name[30];
    int age;
    char address[50];
} record;

// Define the database as an array of records.
record database[MAX_RECORDS];

// Initialize the database with some sample data.
void init_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = i + 1;
        sprintf(database[i].name, "Record %d", i + 1);
        database[i].age = rand() % 100;
        sprintf(database[i].address, "Address %d", i + 1);
    }
}

// Print the database to the console.
void print_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        printf("%d | %-30s | %3d | %-50s\n", database[i].id, database[i].name, database[i].age, database[i].address);
    }
}

// Add a new record to the database.
void add_record(record new_record) {
    // Find the first empty slot in the database.
    int i = 0;
    while (database[i].id != 0 && i < MAX_RECORDS) {
        i++;
    }

    // If there is no empty slot, return an error.
    if (i == MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Add the new record to the database.
    database[i] = new_record;
}

// Delete a record from the database.
void delete_record(int id) {
    // Find the record to delete.
    int i = 0;
    while (database[i].id != id && i < MAX_RECORDS) {
        i++;
    }

    // If the record was not found, return an error.
    if (i == MAX_RECORDS) {
        printf("Error: Record not found.\n");
        return;
    }

    // Delete the record from the database.
    database[i] = (record){0};
}

// Update a record in the database.
void update_record(record updated_record) {
    // Find the record to update.
    int i = 0;
    while (database[i].id != updated_record.id && i < MAX_RECORDS) {
        i++;
    }

    // If the record was not found, return an error.
    if (i == MAX_RECORDS) {
        printf("Error: Record not found.\n");
        return;
    }

    // Update the record in the database.
    database[i] = updated_record;
}

// Search for a record in the database.
record* search_record(int id) {
    // Find the record to search for.
    int i = 0;
    while (database[i].id != id && i < MAX_RECORDS) {
        i++;
    }

    // If the record was not found, return NULL.
    if (i == MAX_RECORDS) {
        return NULL;
    }

    // Return the record.
    return &database[i];
}

// Main function.
int main() {
    // Initialize the database.
    init_database();

    // Print the database.
    printf("Initial database:\n");
    print_database();

    // Add a new record to the database.
    record new_record = {
        .id = MAX_RECORDS + 1,
        .name = "New Record",
        .age = 100,
        .address = "New Address"
    };
    add_record(new_record);

    // Print the database.
    printf("Database after adding a new record:\n");
    print_database();

    // Delete a record from the database.
    delete_record(MAX_RECORDS);

    // Print the database.
    printf("Database after deleting a record:\n");
    print_database();

    // Update a record in the database.
    record updated_record = {
        .id = 1,
        .name = "Updated Record",
        .age = 101,
        .address = "Updated Address"
    };
    update_record(updated_record);

    // Print the database.
    printf("Database after updating a record:\n");
    print_database();

    // Search for a record in the database.
    record* found_record = search_record(3);

    // If the record was found, print it.
    if (found_record != NULL) {
        printf("Found record:\n");
        printf("%d | %-30s | %3d | %-50s\n", found_record->id, found_record->name, found_record->age, found_record->address);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}