//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: active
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

// Define the database as an array of records
Record database[MAX_RECORDS];

// Initialize the database with some sample data
void initialize_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = i + 1;
        sprintf(database[i].name, "Record %d", i + 1);
        sprintf(database[i].address, "Address %d", i + 1);
        sprintf(database[i].phone, "Phone %d", i + 1);
    }
}

// Print the database to the console
void print_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        printf("Record %d:\n", database[i].id);
        printf("Name: %s\n", database[i].name);
        printf("Address: %s\n", database[i].address);
        printf("Phone: %s\n\n", database[i].phone);
    }
}

// Add a new record to the database
void add_record() {
    // Get the user input
    int id;
    char name[50];
    char address[100];
    char phone[20];

    printf("Enter the ID of the new record: ");
    scanf("%d", &id);

    printf("Enter the name of the new record: ");
    scanf("%s", name);

    printf("Enter the address of the new record: ");
    scanf("%s", address);

    printf("Enter the phone number of the new record: ");
    scanf("%s", phone);

    // Create a new record
    Record new_record = {id, name, address, phone};

    // Add the new record to the database
    database[id - 1] = new_record;
}

// Delete a record from the database
void delete_record() {
    // Get the user input
    int id;

    printf("Enter the ID of the record to delete: ");
    scanf("%d", &id);

    // Delete the record from the database
    database[id - 1] = (Record){0, "", "", ""};
}

// Search for a record in the database
void search_record() {
    // Get the user input
    char name[50];

    printf("Enter the name of the record to search for: ");
    scanf("%s", name);

    // Search for the record in the database
    int found = 0;
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, name) == 0) {
            // Print the record
            printf("Record found:\n");
            printf("ID: %d\n", database[i].id);
            printf("Name: %s\n", database[i].name);
            printf("Address: %s\n", database[i].address);
            printf("Phone: %s\n\n", database[i].phone);

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Record not found.\n");
    }
}

// Main function
int main() {
    // Initialize the database
    initialize_database();

    // Print the database
    print_database();

    // Add a new record
    add_record();

    // Print the database
    print_database();

    // Delete a record
    delete_record();

    // Print the database
    print_database();

    // Search for a record
    search_record();

    return 0;
}