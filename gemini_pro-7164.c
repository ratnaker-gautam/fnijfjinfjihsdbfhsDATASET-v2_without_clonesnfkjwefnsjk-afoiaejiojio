//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    int id;
    char name[50];
    char address[100];
    int age;
} record;

// Define the database
record database[MAX_RECORDS];

// Initialize the database
void init_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = 0;
        strcpy(database[i].name, "");
        strcpy(database[i].address, "");
        database[i].age = 0;
    }
}

// Insert a record into the database
void insert_record(record *record) {
    // Find the first empty slot in the database
    int i = 0;
    while (i < MAX_RECORDS && database[i].id != 0) {
        i++;
    }

    // If there is no empty slot, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Database is full\n");
        return;
    }

    // Insert the record into the database
    database[i] = *record;
}

// Delete a record from the database
void delete_record(int id) {
    // Find the record with the given id
    int i = 0;
    while (i < MAX_RECORDS && database[i].id != id) {
        i++;
    }

    // If the record was not found, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Record not found\n");
        return;
    }

    // Delete the record from the database
    database[i].id = 0;
    strcpy(database[i].name, "");
    strcpy(database[i].address, "");
    database[i].age = 0;
}

// Update a record in the database
void update_record(record *record) {
    // Find the record with the given id
    int i = 0;
    while (i < MAX_RECORDS && database[i].id != record->id) {
        i++;
    }

    // If the record was not found, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Record not found\n");
        return;
    }

    // Update the record in the database
    database[i] = *record;
}

// Print the database
void print_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id != 0) {
            printf("Record %d:\n", database[i].id);
            printf("Name: %s\n", database[i].name);
            printf("Address: %s\n", database[i].address);
            printf("Age: %d\n", database[i].age);
            printf("\n");
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Insert some records into the database
    record record1 = {1, "John Doe", "123 Main Street", 30};
    insert_record(&record1);
    record record2 = {2, "Jane Doe", "456 Elm Street", 25};
    insert_record(&record2);

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(1);

    // Print the database
    print_database();

    // Update a record in the database
    record record3 = {2, "Jane Doe", "789 Oak Street", 26};
    update_record(&record3);

    // Print the database
    print_database();

    return 0;
}