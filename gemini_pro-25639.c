//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: protected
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

// Define the current number of records in the database
int num_records = 0;

// Function to add a record to the database
void add_record(int id, char *name, char *address, int age) {
    // Check if the database is full
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Create a new record
    record new_record;
    new_record.id = id;
    strcpy(new_record.name, name);
    strcpy(new_record.address, address);
    new_record.age = age;

    // Add the new record to the database
    database[num_records] = new_record;
    num_records++;
}

// Function to delete a record from the database
void delete_record(int id) {
    // Find the record to be deleted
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

    // Delete the record
    for (i++; i < num_records; i++) {
        database[i - 1] = database[i];
    }
    num_records--;
}

// Function to update a record in the database
void update_record(int id, char *name, char *address, int age) {
    // Find the record to be updated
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

    // Update the record
    strcpy(database[i].name, name);
    strcpy(database[i].address, address);
    database[i].age = age;
}

// Function to print the database
void print_database() {
    // Print the header
    printf("ID\tName\t\tAddress\t\t\tAge\n");

    // Print the records
    int i;
    for (i = 0; i < num_records; i++) {
        printf("%d\t%s\t\t%s\t\t\t%d\n", database[i].id, database[i].name, database[i].address, database[i].age);
    }
}

// Main function
int main() {
    // Add some records to the database
    add_record(1, "John Smith", "123 Main Street", 25);
    add_record(2, "Jane Doe", "456 Elm Street", 30);
    add_record(3, "Bill Jones", "789 Oak Street", 35);

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Print the database
    print_database();

    // Update a record in the database
    update_record(1, "John Doe", "123 Elm Street", 26);

    // Print the database
    print_database();

    return 0;
}