//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: configurable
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
    char phone[20];
} record;

// Define the database as an array of records
record database[MAX_RECORDS];

// Initialize the database with some sample data
void init_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = i + 1;
        sprintf(database[i].name, "Record %d", i + 1);
        sprintf(database[i].address, "Address %d", i + 1);
        sprintf(database[i].phone, "Phone %d", i + 1);
    }
}

// Print the database to the console
void print_database() {
    printf("Database:\n");
    for (int i = 0; i < MAX_RECORDS; i++) {
        printf("Record %d:\n", database[i].id);
        printf("  Name: %s\n", database[i].name);
        printf("  Address: %s\n", database[i].address);
        printf("  Phone: %s\n", database[i].phone);
    }
}

// Add a new record to the database
void add_record(record *record) {
    // Find the first empty slot in the database
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == 0) {
            break;
        }
    }

    // If there is no empty slot, the database is full
    if (i == MAX_RECORDS) {
        printf("Error: Database is full\n");
        return;
    }

    // Add the new record to the database
    database[i] = *record;
}

// Delete a record from the database
void delete_record(int id) {
    // Find the record with the given ID
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == id) {
            break;
        }
    }

    // If the record was not found, it does not exist
    if (i == MAX_RECORDS) {
        printf("Error: Record not found\n");
        return;
    }

    // Delete the record
    database[i].id = 0;
    strcpy(database[i].name, "");
    strcpy(database[i].address, "");
    strcpy(database[i].phone, "");
}

// Search for a record in the database
record *search_record(int id) {
    // Find the record with the given ID
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == id) {
            return &database[i];
        }
    }

    // If the record was not found, it does not exist
    return NULL;
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Print the database
    print_database();

    // Add a new record to the database
    record new_record;
    new_record.id = 101;
    strcpy(new_record.name, "New Record");
    strcpy(new_record.address, "New Address");
    strcpy(new_record.phone, "New Phone");
    add_record(&new_record);

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(101);

    // Print the database
    print_database();

    // Search for a record in the database
    record *record = search_record(101);
    if (record != NULL) {
        printf("Record found:\n");
        printf("  Name: %s\n", record->name);
        printf("  Address: %s\n", record->address);
        printf("  Phone: %s\n", record->phone);
    } else {
        printf("Record not found\n");
    }

    return 0;
}