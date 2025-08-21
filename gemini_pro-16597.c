//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: introspective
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
    char address[100];
} record;

// Define the database
record database[MAX_RECORDS];

// Define the current number of records in the database
int num_records = 0;

// Function to add a record to the database
void add_record(int id, char *name, int age, char *address) {
    // Check if the database is full
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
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
    // Loop through the records in the database
    for (int i = 0; i < num_records; i++) {
        // Print the record
        printf("Record %d:\n", i + 1);
        printf("ID: %d\n", database[i].id);
        printf("Name: %s\n", database[i].name);
        printf("Age: %d\n", database[i].age);
        printf("Address: %s\n", database[i].address);
        printf("\n");
    }
}

// Function to search for a record in the database
record *search_record(int id) {
    // Loop through the records in the database
    for (int i = 0; i < num_records; i++) {
        // Check if the record ID matches the search ID
        if (database[i].id == id) {
            // Return the record
            return &database[i];
        }
    }

    // Return NULL if the record was not found
    return NULL;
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

    // Search for a record in the database
    record *record = search_record(2);

    // Print the record
    if (record != NULL) {
        printf("Record found:\n");
        printf("ID: %d\n", record->id);
        printf("Name: %s\n", record->name);
        printf("Age: %d\n", record->age);
        printf("Address: %s\n", record->address);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}