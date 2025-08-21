//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct record {
    int id;
    char name[20];
    char address[50];
    char phone[20];
} record_t;

// Define the database
record_t database[MAX_RECORDS];

// Initialize the database
void init_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = 0;
        strcpy(database[i].name, "");
        strcpy(database[i].address, "");
        strcpy(database[i].phone, "");
    }
}

// Insert a record into the database
void insert_record(record_t record) {
    // Find the first empty slot in the database
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == 0) {
            break;
        }
    }

    // If there is no empty slot, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Insert the record into the database
    database[i] = record;
}

// Delete a record from the database
void delete_record(int id) {
    // Find the record with the given id
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == id) {
            break;
        }
    }

    // If the record is not found, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Record not found.\n");
        return;
    }

    // Delete the record from the database
    database[i].id = 0;
    strcpy(database[i].name, "");
    strcpy(database[i].address, "");
    strcpy(database[i].phone, "");
}

// Update a record in the database
void update_record(record_t record) {
    // Find the record with the given id
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == record.id) {
            break;
        }
    }

    // If the record is not found, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Record not found.\n");
        return;
    }

    // Update the record in the database
    database[i] = record;
}

// Print the database
void print_database() {
    printf("ID\tName\tAddress\tPhone\n");
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id != 0) {
            printf("%d\t%s\t%s\t%s\n", database[i].id, database[i].name, database[i].address, database[i].phone);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Insert some records into the database
    record_t record1 = {1, "John Doe", "123 Main Street", "555-1212"};
    record_t record2 = {2, "Jane Doe", "456 Elm Street", "555-1213"};
    record_t record3 = {3, "John Smith", "789 Oak Street", "555-1214"};
    insert_record(record1);
    insert_record(record2);
    insert_record(record3);

    // Print the database
    printf("Initial database:\n");
    print_database();

    // Update a record in the database
    record_t updated_record = {2, "Jane Doe", "1010 Pine Street", "555-1215"};
    update_record(updated_record);

    // Print the database
    printf("Updated database:\n");
    print_database();

    // Delete a record from the database
    delete_record(3);

    // Print the database
    printf("Deleted database:\n");
    print_database();

    return 0;
}