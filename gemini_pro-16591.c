//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct record {
    int id;
    char name[50];
    char address[100];
    int age;
} record;

// Define the database
record database[MAX_RECORDS];

// Initialize the database
int num_records = 0;

// Function to add a record to the database
void add_record(record r) {
    // Check if the database is full
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Add the record to the database
    database[num_records++] = r;
}

// Function to delete a record from the database
void delete_record(int id) {
    // Find the record with the given ID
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

    // Delete the record from the database
    for (i++; i < num_records; i++) {
        database[i - 1] = database[i];
    }
    num_records--;
}

// Function to update a record in the database
void update_record(record r) {
    // Find the record with the given ID
    int i;
    for (i = 0; i < num_records; i++) {
        if (database[i].id == r.id) {
            break;
        }
    }

    // Check if the record was found
    if (i == num_records) {
        printf("Error: Record not found.\n");
        return;
    }

    // Update the record in the database
    database[i] = r;
}

// Function to print the database
void print_database() {
    int i;
    for (i = 0; i < num_records; i++) {
        printf("Record %d:\n", i + 1);
        printf("ID: %d\n", database[i].id);
        printf("Name: %s\n", database[i].name);
        printf("Address: %s\n", database[i].address);
        printf("Age: %d\n\n", database[i].age);
    }
}

// Main function
int main() {
    // Add some records to the database
    record r1 = {1, "John Doe", "123 Main Street", 30};
    record r2 = {2, "Jane Doe", "456 Elm Street", 25};
    record r3 = {3, "John Smith", "789 Oak Street", 40};
    add_record(r1);
    add_record(r2);
    add_record(r3);

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Print the database
    print_database();

    // Update a record in the database
    record r4 = {1, "John Doe", "123 Main Street", 31};
    update_record(r4);

    // Print the database
    print_database();

    return 0;
}