//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a field in a record
#define MAX_FIELD_LENGTH 50

// Define the structure of a record
typedef struct record {
    char name[MAX_FIELD_LENGTH];
    char address[MAX_FIELD_LENGTH];
    char phone[MAX_FIELD_LENGTH];
} record;

// Define the database as an array of records
record database[MAX_RECORDS];

// Initialize the database with some sample data
void initialize_database() {
    strcpy(database[0].name, "John Smith");
    strcpy(database[0].address, "123 Main Street");
    strcpy(database[0].phone, "555-1212");

    strcpy(database[1].name, "Jane Doe");
    strcpy(database[1].address, "456 Elm Street");
    strcpy(database[1].phone, "555-1213");

    strcpy(database[2].name, "Bill Jones");
    strcpy(database[2].address, "789 Oak Street");
    strcpy(database[2].phone, "555-1214");
}

// Print the database to the console
void print_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        printf("%s\t%s\t%s\n", database[i].name, database[i].address, database[i].phone);
    }
}

// Add a new record to the database
void add_record(char *name, char *address, char *phone) {
    // Find the first empty record in the database
    int i = 0;
    while (i < MAX_RECORDS && strcmp(database[i].name, "") != 0) {
        i++;
    }

    // If there is an empty record, add the new record to it
    if (i < MAX_RECORDS) {
        strcpy(database[i].name, name);
        strcpy(database[i].address, address);
        strcpy(database[i].phone, phone);
    } else {
        printf("Error: Database is full.\n");
    }
}

// Delete a record from the database by name
void delete_record(char *name) {
    // Find the record with the given name
    int i = 0;
    while (i < MAX_RECORDS && strcmp(database[i].name, name) != 0) {
        i++;
    }

    // If the record is found, delete it
    if (i < MAX_RECORDS) {
        strcpy(database[i].name, "");
        strcpy(database[i].address, "");
        strcpy(database[i].phone, "");
    } else {
        printf("Error: Record not found.\n");
    }
}

// Update a record in the database by name
void update_record(char *name, char *new_name, char *new_address, char *new_phone) {
    // Find the record with the given name
    int i = 0;
    while (i < MAX_RECORDS && strcmp(database[i].name, name) != 0) {
        i++;
    }

    // If the record is found, update it
    if (i < MAX_RECORDS) {
        strcpy(database[i].name, new_name);
        strcpy(database[i].address, new_address);
        strcpy(database[i].phone, new_phone);
    } else {
        printf("Error: Record not found.\n");
    }
}

// Search the database for a record by name
void search_record(char *name) {
    // Find the record with the given name
    int i = 0;
    while (i < MAX_RECORDS && strcmp(database[i].name, name) != 0) {
        i++;
    }

    // If the record is found, print it to the console
    if (i < MAX_RECORDS) {
        printf("%s\t%s\t%s\n", database[i].name, database[i].address, database[i].phone);
    } else {
        printf("Error: Record not found.\n");
    }
}

// Main function
int main() {
    // Initialize the database
    initialize_database();

    // Print the database to the console
    print_database();

    // Add a new record to the database
    add_record("John Doe", "123 Main Street", "555-1215");

    // Print the updated database to the console
    print_database();

    // Delete a record from the database
    delete_record("John Doe");

    // Print the updated database to the console
    print_database();

    // Update a record in the database
    update_record("Jane Doe", "Jane Smith", "456 Elm Street", "555-1216");

    // Print the updated database to the console
    print_database();

    // Search for a record in the database
    search_record("Bill Jones");

    return 0;
}