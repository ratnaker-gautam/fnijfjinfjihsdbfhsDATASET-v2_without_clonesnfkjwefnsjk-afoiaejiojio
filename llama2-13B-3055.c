//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define MAX_RECORDS 50

// Structure to store database records
typedef struct {
    char name[50];
    int age;
} record_t;

// Function to insert a record into the database
void insert_record(record_t** database, int* num_records, char* name, int age) {
    // Check if the database is full
    if (*num_records == DATABASE_SIZE) {
        // If the database is full, remove the oldest record
        remove_oldest_record(database, num_records);
    }

    // Allocate memory for a new record
    record_t* new_record = (record_t*) malloc(sizeof(record_t));
    strcpy(new_record->name, name);
    new_record->age = age;

    // Insert the new record into the database
    (*database)[(*num_records)++] = *new_record;
}

// Function to remove the oldest record from the database
void remove_oldest_record(record_t** database, int* num_records) {
    // Check if the database is not empty
    if (*num_records > 0) {
        // Get the oldest record
        record_t* oldest_record = database[0];

        // Remove the oldest record from the database
        for (int i = 0; i < *num_records; i++) {
            if (database[i] == oldest_record) {
                // Replace the oldest record with the last record
                database[i] = database[*num_records - 1];
                break;
            }
        }

        // Decrease the number of records in the database
        (*num_records)--;
    }
}

// Function to retrieve a record from the database
record_t* retrieve_record(record_t** database, int num_records, char* name) {
    // Check if the database is not empty
    if (num_records > 0) {
        // Search for the record in the database
        for (int i = 0; i < num_records; i++) {
            if (strcmp(database[i]->name, name) == 0) {
                return database[i];
            }
        }
    }

    // Return a null pointer if the record is not found
    return NULL;
}

// Function to search for a record in the database
int search_record(record_t** database, int num_records, char* name) {
    // Check if the database is not empty
    if (num_records > 0) {
        // Search for the record in the database
        for (int i = 0; i < num_records; i++) {
            if (strcmp(database[i]->name, name) == 0) {
                return 1;
            }
        }
    }

    // Return 0 if the record is not found
    return 0;
}

int main() {
    // Create a database with 1000 slots
    record_t** database = (record_t**) malloc(DATABASE_SIZE * sizeof(record_t*));
    int num_records = 0;

    // Insert some records into the database
    insert_record(database, &num_records, "Alice", 25);
    insert_record(database, &num_records, "Bob", 30);
    insert_record(database, &num_records, "Charlie", 35);

    // Search for a record in the database
    if (search_record(database, num_records, "Alice")) {
        printf("Found Alice's record\n");
    } else {
        printf("Did not find Alice's record\n");
    }

    // Remove the oldest record from the database
    remove_oldest_record(database, &num_records);

    // Print the contents of the database
    for (int i = 0; i < num_records; i++) {
        printf("%d. %s %d\n", i + 1, database[i]->name, database[i]->age);
    }

    // Free the memory allocated for the database
    free(database);

    return 0;
}