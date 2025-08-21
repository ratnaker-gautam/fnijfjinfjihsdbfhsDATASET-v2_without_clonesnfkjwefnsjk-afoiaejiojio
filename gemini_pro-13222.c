//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    int id;
    char name[50];
    char address[100];
    int age;
} Record;

// Create a database of records
Record database[MAX_RECORDS];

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
void insert_record(Record record) {
    // Find the first empty slot in the database
    int i = 0;
    while (database[i].id != 0 && i < MAX_RECORDS) {
        i++;
    }

    // If there is an empty slot, insert the record into it
    if (i < MAX_RECORDS) {
        database[i] = record;
    } else {
        // If there is no empty slot, print an error message
        printf("Error: Database is full.\n");
    }
}

// Delete a record from the database
void delete_record(int id) {
    // Find the record with the given ID
    int i = 0;
    while (database[i].id != id && i < MAX_RECORDS) {
        i++;
    }

    // If the record is found, delete it
    if (i < MAX_RECORDS) {
        database[i] = (Record){0, "", "", 0};
    } else {
        // If the record is not found, print an error message
        printf("Error: Record not found.\n");
    }
}

// Update a record in the database
void update_record(Record record) {
    // Find the record with the given ID
    int i = 0;
    while (database[i].id != record.id && i < MAX_RECORDS) {
        i++;
    }

    // If the record is found, update it
    if (i < MAX_RECORDS) {
        database[i] = record;
    } else {
        // If the record is not found, print an error message
        printf("Error: Record not found.\n");
    }
}

// Print the database
void print_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id != 0) {
            printf("Record %d:\n", i + 1);
            printf("  ID: %d\n", database[i].id);
            printf("  Name: %s\n", database[i].name);
            printf("  Address: %s\n", database[i].address);
            printf("  Age: %d\n", database[i].age);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Insert some records into the database
    Record record1 = {1, "John Doe", "123 Main Street", 30};
    Record record2 = {2, "Jane Doe", "456 Elm Street", 25};
    Record record3 = {3, "John Smith", "789 Oak Street", 40};
    insert_record(record1);
    insert_record(record2);
    insert_record(record3);

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Update a record in the database
    Record record4 = {3, "John Smith", "999 Oak Street", 45};
    update_record(record4);

    // Print the database again
    print_database();

    return 0;
}