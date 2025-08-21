//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    int id;
    char name[50];
    int age;
    char address[100];
} record;

// Define the database as an array of records
record database[MAX_RECORDS];

// Initialize the database with some sample data
void initialize_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = i + 1;
        strcpy(database[i].name, "John Doe");
        database[i].age = 30;
        strcpy(database[i].address, "123 Main Street");
    }
}

// Print the database to the console
void print_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        printf("Record %d:\n", i + 1);
        printf("ID: %d\n", database[i].id);
        printf("Name: %s\n", database[i].name);
        printf("Age: %d\n", database[i].age);
        printf("Address: %s\n", database[i].address);
        printf("\n");
    }
}

// Add a new record to the database
void add_record() {
    // Get the new record's data from the user
    int id;
    printf("Enter the new record's ID: ");
    scanf("%d", &id);
    char name[50];
    printf("Enter the new record's name: ");
    scanf("%s", name);
    int age;
    printf("Enter the new record's age: ");
    scanf("%d", &age);
    char address[100];
    printf("Enter the new record's address: ");
    scanf("%s", address);

    // Find an empty slot in the database to store the new record
    int empty_slot = -1;
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == 0) {
            empty_slot = i;
            break;
        }
    }

    // If there is no empty slot, then the database is full
    if (empty_slot == -1) {
        printf("The database is full. Cannot add a new record.\n");
        return;
    }

    // Store the new record in the empty slot
    database[empty_slot].id = id;
    strcpy(database[empty_slot].name, name);
    database[empty_slot].age = age;
    strcpy(database[empty_slot].address, address);
}

// Delete a record from the database
void delete_record() {
    // Get the ID of the record to be deleted from the user
    int id;
    printf("Enter the ID of the record to be deleted: ");
    scanf("%d", &id);

    // Find the record in the database
    int record_index = -1;
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == id) {
            record_index = i;
            break;
        }
    }

    // If the record is not found, then print an error message
    if (record_index == -1) {
        printf("Record not found.\n");
        return;
    }

    // Delete the record from the database
    database[record_index].id = 0;
    strcpy(database[record_index].name, "");
    database[record_index].age = 0;
    strcpy(database[record_index].address, "");
}

// Search the database for a record
void search_record() {
    // Get the search term from the user
    char search_term[50];
    printf("Enter the search term: ");
    scanf("%s", search_term);

    // Search the database for the record
    int found = 0;
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strstr(database[i].name, search_term) != NULL) {
            printf("Record found:\n");
            printf("ID: %d\n", database[i].id);
            printf("Name: %s\n", database[i].name);
            printf("Age: %d\n", database[i].age);
            printf("Address: %s\n", database[i].address);
            printf("\n");
            found = 1;
        }
    }

    // If the record is not found, then print an error message
    if (!found) {
        printf("Record not found.\n");
    }
}

// Main function
int main() {
    // Initialize the database
    initialize_database();

    // Print the database to the console
    printf("Initial database:\n");
    print_database();

    // Add a new record to the database
    add_record();

    // Print the database to the console
    printf("Database after adding a new record:\n");
    print_database();

    // Delete a record from the database
    delete_record();

    // Print the database to the console
    printf("Database after deleting a record:\n");
    print_database();

    // Search the database for a record
    search_record();

    return 0;
}