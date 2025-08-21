//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the database structure
typedef struct {
    int id;
    char name[256];
    char address[256];
    char phone[256];
} record;

// Define the database
record database[100];

// Initialize the database
void init_database() {
    for (int i = 0; i < 100; i++) {
        database[i].id = -1;
        strcpy(database[i].name, "");
        strcpy(database[i].address, "");
        strcpy(database[i].phone, "");
    }
}

// Add a record to the database
void add_record(record record) {
    for (int i = 0; i < 100; i++) {
        if (database[i].id == -1) {
            database[i] = record;
            break;
        }
    }
}

// Delete a record from the database
void delete_record(int id) {
    for (int i = 0; i < 100; i++) {
        if (database[i].id == id) {
            database[i].id = -1;
            strcpy(database[i].name, "");
            strcpy(database[i].address, "");
            strcpy(database[i].phone, "");
            break;
        }
    }
}

// Update a record in the database
void update_record(record record) {
    for (int i = 0; i < 100; i++) {
        if (database[i].id == record.id) {
            database[i] = record;
            break;
        }
    }
}

// Print the database
void print_database() {
    for (int i = 0; i < 100; i++) {
        if (database[i].id != -1) {
            printf("ID: %d\n", database[i].id);
            printf("Name: %s\n", database[i].name);
            printf("Address: %s\n", database[i].address);
            printf("Phone: %s\n\n", database[i].phone);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Add some records to the database
    record record1 = {1, "John Doe", "123 Main Street", "555-1212"};
    add_record(record1);
    record record2 = {2, "Jane Doe", "456 Elm Street", "555-1213"};
    add_record(record2);
    record record3 = {3, "John Smith", "789 Oak Street", "555-1214"};
    add_record(record3);

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Print the database again
    print_database();

    // Update a record in the database
    record record4 = {1, "John Doe", "123 Main Street", "555-1215"};
    update_record(record4);

    // Print the database again
    print_database();

    return 0;
}