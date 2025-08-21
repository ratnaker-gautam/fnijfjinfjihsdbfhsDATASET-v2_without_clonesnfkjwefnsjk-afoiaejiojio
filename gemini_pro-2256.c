//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the database
#define MAX_DB_SIZE 100

// Define the structure of a record in the database
typedef struct {
    int id;
    char name[50];
    int age;
} record;

// Define the database
record db[MAX_DB_SIZE];

// Define the current size of the database
int db_size = 0;

// Function to insert a record into the database
void insert_record(int id, char *name, int age) {
    // Check if the database is full
    if (db_size == MAX_DB_SIZE) {
        printf("Error: Database is full.\n");
        return;
    }

    // Create a new record
    record new_record;
    new_record.id = id;
    strcpy(new_record.name, name);
    new_record.age = age;

    // Add the new record to the database
    db[db_size] = new_record;
    db_size++;
}

// Function to search for a record in the database by ID
record* search_record_by_id(int id) {
    // Iterate over the database
    for (int i = 0; i < db_size; i++) {
        // Check if the ID matches
        if (db[i].id == id) {
            // Return the record
            return &db[i];
        }
    }

    // Return NULL if the record was not found
    return NULL;
}

// Function to delete a record from the database by ID
void delete_record_by_id(int id) {
    // Find the record in the database
    record* record_to_delete = search_record_by_id(id);

    // Check if the record was found
    if (record_to_delete == NULL) {
        printf("Error: Record not found.\n");
        return;
    }

    // Delete the record
    for (int i = 0; i < db_size; i++) {
        if (&db[i] == record_to_delete) {
            // Shift the remaining records down
            for (int j = i + 1; j < db_size; j++) {
                db[j - 1] = db[j];
            }

            // Decrement the size of the database
            db_size--;

            // Return
            return;
        }
    }
}

// Function to print the database
void print_database() {
    // Iterate over the database
    for (int i = 0; i < db_size; i++) {
        // Print the record
        printf("Record %d: ID = %d, Name = %s, Age = %d\n", i + 1, db[i].id, db[i].name, db[i].age);
    }
}

// Main function
int main() {
    // Insert some records into the database
    insert_record(1, "John", 20);
    insert_record(2, "Mary", 25);
    insert_record(3, "Bob", 30);

    // Search for a record in the database by ID
    record* record = search_record_by_id(2);

    // Print the record
    if (record != NULL) {
        printf("Record found: ID = %d, Name = %s, Age = %d\n", record->id, record->name, record->age);
    } else {
        printf("Record not found.\n");
    }

    // Delete a record from the database by ID
    delete_record_by_id(3);

    // Print the database
    print_database();

    return 0;
}