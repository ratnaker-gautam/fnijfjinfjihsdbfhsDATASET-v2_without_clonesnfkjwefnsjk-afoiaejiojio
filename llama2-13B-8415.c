//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define RECORD_SIZE 50

// Structure to store a single record
typedef struct {
    char name[30];
    int age;
    char address[50];
} record_t;

// Function to insert a record into the database
void insert_record(record_t** database, int* size, const char* name, int age, const char* address) {
    int i;

    // Check if the database is full, if so, double the size
    if (*size == DATABASE_SIZE) {
        *size *= 2;
        record_t** new_database = realloc(*database, *size * sizeof(record_t));
        if (!new_database) {
            printf("Error: Could not allocate memory for the new database\n");
            exit(1);
        }
        *database = new_database;
    }

    // Find an empty slot in the database
    for (i = 0; i < *size; i++) {
        if (!(*database)[i].name[0]) {
            break;
        }
    }

    // Insert the record into the database
    strcpy((*database)[i].name, name);
    (*database)[i].age = age;
    strcpy((*database)[i].address, address);

    // Update the size of the database
    *size++;
}

// Function to search for a record in the database
record_t* search_record(record_t** database, int size, const char* name) {
    int i;

    // Search through the database for the record
    for (i = 0; i < size; i++) {
        if (!strcmp((*database)[i].name, name)) {
            return &(*database)[i];
        }
    }

    // If the record is not found, return a null pointer
    return NULL;
}

// Function to print all the records in the database
void print_records(record_t** database, int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("%s %d %s\n", (*database)[i].name, (*database)[i].age, (*database)[i].address);
    }
}

int main() {
    record_t** database;
    int size = 0;

    // Create the database with an initial size of 1000 slots
    database = malloc(DATABASE_SIZE * sizeof(record_t*));
    if (!database) {
        printf("Error: Could not allocate memory for the database\n");
        exit(1);
    }

    // Insert some records into the database
    insert_record(&database, &size, "Alice", 25, "123 Main St");
    insert_record(&database, &size, "Bob", 30, "456 Elm St");
    insert_record(&database, &size, "Charlie", 35, "789 Oak St");

    // Search for a record in the database
    record_t* found_record = search_record(&database, size, "Alice");
    if (found_record) {
        printf("Found record: %s %d %s\n", found_record->name, found_record->age, found_record->address);
    } else {
        printf("Record not found\n");
    }

    // Print all the records in the database
    print_records(&database, size);

    // Free the memory allocated for the database
    free(database);

    return 0;
}