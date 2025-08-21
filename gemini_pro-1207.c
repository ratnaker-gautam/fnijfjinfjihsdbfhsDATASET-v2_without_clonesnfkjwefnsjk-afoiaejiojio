//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: genious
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

// Define the database
record database[MAX_RECORDS];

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
void add_record(int id, char *name, char *address, char *phone) {
    // Find the first empty record
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == 0) {
            break;
        }
    }

    // If there are no empty records, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Database is full\n");
        return;
    }

    // Add the record to the database
    database[i].id = id;
    strcpy(database[i].name, name);
    strcpy(database[i].address, address);
    strcpy(database[i].phone, phone);
}

// Delete a record from the database
void delete_record(int id) {
    // Find the record to delete
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == id) {
            break;
        }
    }

    // If the record is not found, return an error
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

    // Add some records to the database
    add_record(1, "John Doe", "123 Main Street", "555-1212");
    add_record(2, "Jane Smith", "456 Elm Street", "555-1213");
    add_record(3, "Bill Jones", "789 Oak Street", "555-1214");

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Print the database
    print_database();

    return 0;
}