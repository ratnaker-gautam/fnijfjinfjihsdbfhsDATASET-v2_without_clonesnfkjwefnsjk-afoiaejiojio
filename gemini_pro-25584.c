//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our database will be a simple array of records.
typedef struct {
    char name[20];
    int age;
    char address[50];
} record;

// We'll define a maximum number of records our database can hold.
#define MAX_RECORDS 100

// Our database is an array of records.
record database[MAX_RECORDS];

// The number of records currently in the database.
int num_records = 0;

// Function to insert a new record into the database.
void insert_record(char *name, int age, char *address) {
    // Check if the database is full.
    if (num_records == MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Copy the new record into the database.
    strcpy(database[num_records].name, name);
    database[num_records].age = age;
    strcpy(database[num_records].address, address);

    // Increment the number of records.
    num_records++;
}

// Function to print the entire database.
void print_database() {
    // Loop through each record in the database.
    for (int i = 0; i < num_records; i++) {
        // Print the record's data.
        printf("%s, %d, %s\n", database[i].name, database[i].age, database[i].address);
    }
}

// Function to delete a record from the database.
void delete_record(char *name) {
    // Find the record with the given name.
    int index = -1;
    for (int i = 0; i < num_records; i++) {
        if (strcmp(database[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the record was not found, print an error message.
    if (index == -1) {
        printf("Error: Record not found.\n");
        return;
    }

    // Shift the records after the deleted record down one.
    for (int i = index; i < num_records - 1; i++) {
        database[i] = database[i + 1];
    }

    // Decrement the number of records.
    num_records--;
}

// Function to update a record in the database.
void update_record(char *name, int age, char *address) {
    // Find the record with the given name.
    int index = -1;
    for (int i = 0; i < num_records; i++) {
        if (strcmp(database[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the record was not found, print an error message.
    if (index == -1) {
        printf("Error: Record not found.\n");
        return;
    }

    // Update the record's data.
    strcpy(database[index].name, name);
    database[index].age = age;
    strcpy(database[index].address, address);
}

// Main function.
int main() {
    // Insert some sample records into the database.
    insert_record("John Doe", 30, "123 Main Street");
    insert_record("Jane Doe", 25, "456 Elm Street");
    insert_record("Bill Smith", 40, "789 Oak Street");

    // Print the database.
    print_database();

    // Delete a record from the database.
    delete_record("Jane Doe");

    // Update a record in the database.
    update_record("John Doe", 31, "999 Maple Street");

    // Print the database again.
    print_database();

    return 0;
}