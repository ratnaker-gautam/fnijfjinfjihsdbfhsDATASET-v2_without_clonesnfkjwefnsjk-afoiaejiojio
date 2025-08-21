//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DB_NAME "mydatabase"
#define MAX_RECORDS 100
#define RECORD_SIZE 50

// Structure to hold a single record
typedef struct {
    char name[50];
    char address[50];
    int age;
} record_t;

// Function to insert a record into the database
void insert_record(record_t *record) {
    // Open the database file in write mode
    FILE *db_file = fopen(DB_NAME, "w");

    // Check if the file was opened successfully
    if (db_file == NULL) {
        perror("Failed to open database file");
        return;
    }

    // Write the record to the database file
    fprintf(db_file, "%s %s %d\n", record->name, record->address, record->age);

    // Close the database file
    fclose(db_file);
}

// Function to search for a record in the database
record_t *search_record(char *name) {
    // Open the database file in read mode
    FILE *db_file = fopen(DB_NAME, "r");

    // Check if the file was opened successfully
    if (db_file == NULL) {
        perror("Failed to open database file");
        return NULL;
    }

    // Read the records from the database file
    char line[50];
    while (fgets(line, 50, db_file)) {
        // Check if the record matches the name
        if (strcmp(line, name) == 0) {
            // Return the record
            record_t *record = (record_t *)malloc(sizeof(record_t));
            sscanf(line, "%s %s %d", record->name, record->address, &record->age);
            return record;
        }
    }

    // If the record was not found, return NULL
    return NULL;
}

// Function to update a record in the database
void update_record(record_t *record) {
    // Open the database file in write mode
    FILE *db_file = fopen(DB_NAME, "w");

    // Check if the file was opened successfully
    if (db_file == NULL) {
        perror("Failed to open database file");
        return;
    }

    // Write the updated record to the database file
    fprintf(db_file, "%s %s %d\n", record->name, record->address, record->age);

    // Close the database file
    fclose(db_file);
}

// Function to delete a record from the database
void delete_record(char *name) {
    // Open the database file in write mode
    FILE *db_file = fopen(DB_NAME, "w");

    // Check if the file was opened successfully
    if (db_file == NULL) {
        perror("Failed to open database file");
        return;
    }

    // Search for the record in the database file
    record_t *record = search_record(name);

    // If the record was found, delete it
    if (record != NULL) {
        fprintf(db_file, "%s %s %d\n", record->name, record->address, record->age);
    }

    // Close the database file
    fclose(db_file);
}

int main() {
    // Create some records
    record_t records[MAX_RECORDS] = {
        {"Alice", "123 Main St", 25},
        {"Bob", "456 Elm St", 30},
        {"Charlie", "789 Oak St", 35},
    };

    // Insert the records into the database
    for (int i = 0; i < MAX_RECORDS; i++) {
        insert_record(&records[i]);
    }

    // Search for a record
    char *name = "Alice";
    record_t *record = search_record(name);

    // Update a record
    record->age = 30;
    update_record(record);

    // Delete a record
    delete_record("Bob");

    return 0;
}