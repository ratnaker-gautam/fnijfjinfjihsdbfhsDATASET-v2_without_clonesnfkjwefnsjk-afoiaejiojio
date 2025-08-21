//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define RECORD_SIZE 50

// Structure to store records in the database
typedef struct {
    char name[50];
    int age;
    char address[100];
} record_t;

// Function to insert a record into the database
void insert_record(record_t *database, int size, char *name, int age, char *address) {
    int i = 0;
    for (i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            break;
        }
    }
    if (i == size) {
        printf("Record already exists! Ignoring insertion...\n");
        return;
    }
    strcpy(database[i].name, name);
    database[i].age = age;
    strcpy(database[i].address, address);
}

// Function to search for a record in the database
record_t *search_record(record_t *database, int size, char *name) {
    int i = 0;
    for (i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return &database[i];
        }
    }
    return NULL;
}

// Function to delete a record from the database
void delete_record(record_t *database, int size, char *name) {
    int i = 0;
    for (i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            break;
        }
    }
    if (i == size) {
        printf("Record not found! Ignoring deletion...\n");
        return;
    }
    memset(&database[i], 0, sizeof(record_t));
}

// Function to display all records in the database
void display_records(record_t *database, int size) {
    int i = 0;
    for (i = 0; i < size; i++) {
        printf("%d. %s (%d) %s\n", i + 1, database[i].name, database[i].age, database[i].address);
    }
}

int main() {
    record_t database[DATABASE_SIZE];
    int size = 0;

    // Insert some records into the database
    insert_record(database, DATABASE_SIZE, "Alice", 25, "123 Main St");
    insert_record(database, DATABASE_SIZE, "Bob", 30, "456 Elm St");
    insert_record(database, DATABASE_SIZE, "Charlie", 35, "789 Oak St");

    // Search for a record in the database
    record_t *found_record = search_record(database, DATABASE_SIZE, "Bob");
    if (found_record != NULL) {
        printf("Found record: %s (%d) %s\n", found_record->name, found_record->age, found_record->address);
    } else {
        printf("Record not found...\n");
    }

    // Delete a record from the database
    delete_record(database, DATABASE_SIZE, "Charlie");

    // Display all records in the database
    display_records(database, DATABASE_SIZE);

    return 0;
}