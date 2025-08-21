//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    char name[50];
    int age;
    char address[100];
} record;

// Define the database
record database[MAX_RECORDS];

// Initialize the database
void initialize_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        strcpy(database[i].name, "");
        database[i].age = 0;
        strcpy(database[i].address, "");
    }
}

// Add a record to the database
void add_record(char *name, int age, char *address) {
    // Find the first empty record in the database
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, "") == 0) {
            break;
        }
    }

    // If there is no empty record, print an error message and return
    if (i == MAX_RECORDS) {
        printf("Error: Database is full!\n");
        return;
    }

    // Copy the new record into the database
    strcpy(database[i].name, name);
    database[i].age = age;
    strcpy(database[i].address, address);
}

// Delete a record from the database
void delete_record(char *name) {
    // Find the record with the given name
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, name) == 0) {
            break;
        }
    }

    // If the record is not found, print an error message and return
    if (i == MAX_RECORDS) {
        printf("Error: Record not found!\n");
        return;
    }

    // Delete the record by setting all of its fields to empty
    strcpy(database[i].name, "");
    database[i].age = 0;
    strcpy(database[i].address, "");
}

// Print the database
void print_database() {
    // Print the header
    printf("Name\tAge\tAddress\n");

    // Print each record in the database
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, "") != 0) {
            printf("%s\t%d\t%s\n", database[i].name, database[i].age, database[i].address);
        }
    }
}

// Get a record from the database
record *get_record(char *name) {
    // Find the record with the given name
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, name) == 0) {
            break;
        }
    }

    // If the record is not found, return NULL
    if (i == MAX_RECORDS) {
        return NULL;
    }

    // Return the record
    return &database[i];
}

// Main function
int main() {
    // Initialize the database
    initialize_database();

    // Add some records to the database
    add_record("John Doe", 30, "123 Main Street");
    add_record("Jane Doe", 25, "456 Elm Street");
    add_record("John Smith", 40, "789 Oak Street");

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record("John Doe");

    // Print the database
    print_database();

    // Get a record from the database
    record *record = get_record("Jane Doe");

    // Print the record
    if (record != NULL) {
        printf("Name: %s\n", record->name);
        printf("Age: %d\n", record->age);
        printf("Address: %s\n", record->address);
    } else {
        printf("Error: Record not found!\n");
    }

    return 0;
}