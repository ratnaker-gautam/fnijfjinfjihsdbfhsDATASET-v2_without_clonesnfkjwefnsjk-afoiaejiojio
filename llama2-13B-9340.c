//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define MAX_RECORDS 50

// Structure to hold a single record
typedef struct {
    char name[50];
    int age;
} record_t;

// Function to initialize the database
void init_database(record_t *database) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        database[i].name[0] = '\0';
        database[i].age = rand() % 100 + 1;
    }
}

// Function to add a new record to the database
void add_record(record_t *database, char *name, int age) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(database[i].name, name) == 0) {
            // Record already exists, update the age
            database[i].age = age;
            return;
        }
    }
    // Record does not exist, add it to the end of the database
    strcpy(database[i].name, name);
    database[i].age = age;
    i++;
}

// Function to retrieve a record from the database
record_t *get_record(record_t *database, char *name) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return &database[i];
        }
    }
    return NULL;
}

// Function to delete a record from the database
void delete_record(record_t *database, char *name) {
    int i;
    for (i = 0; i < DATABASE_SIZE; i++) {
        if (strcmp(database[i].name, name) == 0) {
            // Found the record to delete
            // Shift all subsequent records over
            for (int j = i; j < DATABASE_SIZE - 1; j++) {
                database[j] = database[j + 1];
            }
            // Set the last record to null
            database[DATABASE_SIZE - 1].name[0] = '\0';
            return;
        }
    }
}

int main() {
    record_t database[DATABASE_SIZE];
    init_database(database);

    // Add some records
    add_record(database, "Alice", 25);
    add_record(database, "Bob", 30);
    add_record(database, "Charlie", 20);

    // Retrieve a record
    record_t *alice = get_record(database, "Alice");
    printf("Alice's age is %d\n", alice->age);

    // Delete a record
    delete_record(database, "Bob");

    // Print the remaining records
    for (int i = 0; i < DATABASE_SIZE; i++) {
        printf("%s %d\n", database[i].name, database[i].age);
    }

    return 0;
}