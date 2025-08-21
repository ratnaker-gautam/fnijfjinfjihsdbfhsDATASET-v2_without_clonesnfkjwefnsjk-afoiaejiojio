//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 100
#define RECORD_SIZE 50

// Structure to store database records
typedef struct {
    char name[RECORD_SIZE];
    char address[RECORD_SIZE];
    int age;
} record_t;

// Array to store database records
record_t database[DATABASE_SIZE];

// Function to insert a record into the database
void insert_record(char *name, char *address, int age) {
    int i;

    // Find an empty slot in the database
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (database[i].name[0] == '\0') {
            break;
        }
    }

    // If no empty slots found, reject the record
    if (i == DATABASE_SIZE) {
        printf("Database is full! Cannot insert new record.\n");
        return;
    }

    // Copy the record data into the database
    strcpy(database[i].name, name);
    strcpy(database[i].address, address);
    database[i].age = age;

    // Print a success message
    printf("Record inserted successfully!\n");
}

// Function to retrieve a record from the database
record_t *retrieve_record(char *name) {
    int i;

    // Search for the record in the database
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return &database[i];
        }
    }

    // If the record is not found, return a null pointer
    return NULL;
}

// Function to update a record in the database
void update_record(char *name, char *address, int age) {
    record_t *record = retrieve_record(name);

    // If the record is found, update its data
    if (record != NULL) {
        strcpy(record->address, address);
        record->age = age;
    }

    // Print an update success message
    printf("Record updated successfully!\n");
}

// Function to delete a record from the database
void delete_record(char *name) {
    int i;

    // Search for the record in the database
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(database[i].name, name) == 0) {
            // If the record is found, delete it
            memset(database[i].name, 0, RECORD_SIZE);
            memset(database[i].address, 0, RECORD_SIZE);
            database[i].age = 0;
            break;
        }
    }

    // Print a delete success message
    printf("Record deleted successfully!\n");
}

int main() {
    // Initialize the database
    for (int i = 0; i < DATABASE_SIZE; i++) {
        strcpy(database[i].name, "Empty");
        strcpy(database[i].address, "N/A");
        database[i].age = 0;
    }

    // Insert some records
    insert_record("Alice", "123 Main St", 25);
    insert_record("Bob", "456 Elm St", 30);
    insert_record("Charlie", "789 Oak St", 35);

    // Retrieve a record
    record_t *alice = retrieve_record("Alice");
    if (alice != NULL) {
        printf("Alice's name: %s\n", alice->name);
        printf("Alice's address: %s\n", alice->address);
        printf("Alice's age: %d\n", alice->age);
    }

    // Update a record
    update_record("Alice", "456 Elm St", 30);

    // Delete a record
    delete_record("Bob");

    return 0;
}