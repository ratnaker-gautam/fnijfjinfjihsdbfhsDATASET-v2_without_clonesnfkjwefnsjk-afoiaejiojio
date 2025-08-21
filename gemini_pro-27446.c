//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: standalone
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
} Record;

// Define the database
Record database[MAX_RECORDS];

// Initialize the database
void init_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = 0;
        strcpy(database[i].name, "");
        strcpy(database[i].address, "");
        strcpy(database[i].phone, "");
    }
}

// Add a record to the database
void add_record(Record record) {
    // Find the first empty slot in the database
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == 0) {
            break;
        }
    }

    // If there is no empty slot, print an error message and return
    if (i == MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Add the record to the database
    database[i] = record;
}

// Delete a record from the database
void delete_record(int id) {
    // Find the record with the specified ID
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == id) {
            break;
        }
    }

    // If the record is not found, print an error message and return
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

// Print the database
void print_database() {
    printf("ID\tName\t\tAddress\t\t\tPhone\n");
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id != 0) {
            printf("%d\t%s\t\t%s\t\t\t%s\n", database[i].id, database[i].name, database[i].address, database[i].phone);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Add some records to the database
    Record record1 = {1, "John Doe", "123 Main Street", "555-1212"};
    Record record2 = {2, "Jane Doe", "456 Elm Street", "555-1213"};
    Record record3 = {3, "John Smith", "789 Oak Street", "555-1214"};
    add_record(record1);
    add_record(record2);
    add_record(record3);

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Print the database again
    print_database();

    return 0;
}