//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: automated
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

// Define the current number of records in the database
int num_records = 0;

// Function to add a record to the database
void add_record(int id, char* name, char* address, char* phone) {
    // Check if the database is full
    if (num_records == MAX_RECORDS) {
        printf("Database is full!\n");
        return;
    }

    // Find the first empty record
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == 0) {
            break;
        }
    }

    // Add the record to the database
    database[i].id = id;
    strcpy(database[i].name, name);
    strcpy(database[i].address, address);
    strcpy(database[i].phone, phone);

    // Increment the number of records in the database
    num_records++;
}

// Function to delete a record from the database
void delete_record(int id) {
    // Find the record with the given ID
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == id) {
            break;
        }
    }

    // If the record was not found, return
    if (i == MAX_RECORDS) {
        printf("Record not found!\n");
        return;
    }

    // Delete the record from the database
    database[i].id = 0;
    strcpy(database[i].name, "");
    strcpy(database[i].address, "");
    strcpy(database[i].phone, "");

    // Decrement the number of records in the database
    num_records--;
}

// Function to print the database
void print_database() {
    // Print the header
    printf("ID\tName\tAddress\t\tPhone\n");

    // Print the records
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id != 0) {
            printf("%d\t%s\t%s\t%s\n", database[i].id, database[i].name, database[i].address, database[i].phone);
        }
    }
}

// Main function
int main() {
    // Add some records to the database
    add_record(1, "John Doe", "123 Main Street", "555-1212");
    add_record(2, "Jane Doe", "456 Elm Street", "555-1213");
    add_record(3, "Bob Smith", "789 Oak Street", "555-1214");

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Print the database
    print_database();

    return 0;
}