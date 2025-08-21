//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 5

// Structure to store a record
typedef struct {
    char name[50];
    int age;
    float salary;
} record_t;

// Function to insert a record
void insert_record(record_t **database, int *num_records, char *name, int age, float salary) {
    int i;

    // Check if the database is full
    if (*num_records >= MAX_RECORDS) {
        printf("Error: Database is full, cannot insert new record\n");
        return;
    }

    // Find an empty slot in the database
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i] == NULL) {
            break;
        }
    }

    // If an empty slot is found, insert the new record
    if (i < MAX_RECORDS) {
        database[i] = (record_t *)malloc(sizeof(record_t));
        strcpy(database[i]->name, name);
        database[i]->age = age;
        database[i]->salary = salary;
        (*num_records)++;
        printf("Record inserted successfully\n");
    } else {
        printf("Error: No empty slots available in the database\n");
    }
}

// Function to retrieve a record
record_t *retrieve_record(record_t **database, int *num_records, char *name) {
    int i;

    // Check if the database is empty
    if (*num_records == 0) {
        printf("Error: Database is empty, no records found\n");
        return NULL;
    }

    // Search for the record in the database
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i]->name, name) == 0) {
            break;
        }
    }

    // If the record is found, return it
    if (i < MAX_RECORDS) {
        return database[i];
    } else {
        printf("Error: Record not found in the database\n");
        return NULL;
    }
}

// Function to delete a record
void delete_record(record_t **database, int *num_records, char *name) {
    int i;

    // Check if the database is empty
    if (*num_records == 0) {
        printf("Error: Database is empty, no records found\n");
        return;
    }

    // Search for the record in the database
    for (i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i]->name, name) == 0) {
            break;
        }
    }

    // If the record is found, delete it
    if (i < MAX_RECORDS) {
        free(database[i]);
        (*num_records)--;
        printf("Record deleted successfully\n");
    } else {
        printf("Error: Record not found in the database\n");
    }
}

int main() {
    record_t *database[MAX_RECORDS];
    int num_records = 0;

    // Initialize the database with some sample records
    insert_record(database, &num_records, "Alice", 25, 50000.0f);
    insert_record(database, &num_records, "Bob", 30, 60000.0f);
    insert_record(database, &num_records, "Charlie", 35, 70000.0f);

    // Retrieve a record
    record_t *record = retrieve_record(database, &num_records, "Alice");
    if (record != NULL) {
        printf("Retrieved record: name = %s, age = %d, salary = %f\n", record->name, record->age, record->salary);
    } else {
        printf("Error: Record not found in the database\n");
    }

    // Delete a record
    delete_record(database, &num_records, "Bob");

    // Print the remaining records
    for (int i = 0; i < num_records; i++) {
        printf("Record %d: name = %s, age = %d, salary = %f\n", i, database[i]->name, database[i]->age, database[i]->salary);
    }

    return 0;
}