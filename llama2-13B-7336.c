//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATABASE_SIZE 1000
#define RECORD_SIZE 50

// Structure to hold a single record in the database
typedef struct {
    char name[30];
    int age;
    char address[50];
} record_t;

// Function to insert a record into the database
void insert_record(record_t *database, int size, char *name, int age, char *address) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            // Record already exists, update the age and address
            database[i].age = age;
            strcpy(database[i].address, address);
            return;
        }
    }
    // Record does not exist, add it to the end of the database
    strcpy(database[i].name, name);
    database[i].age = age;
    strcpy(database[i].address, address);
    i++;
}

// Function to search for a record in the database
int search_record(record_t *database, int size, char *name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to display all records in the database
void display_records(record_t *database, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d - %s (%d) - %s\n", i, database[i].name, database[i].age, database[i].address);
    }
}

int main() {
    record_t database[DATABASE_SIZE];
    int i, j, k;
    char name[30];
    int age;
    char address[50];

    // Initialize the database with some sample records
    for (i = 0; i < DATABASE_SIZE; i++) {
        strcpy(database[i].name, "John");
        database[i].age = 25;
        strcpy(database[i].address, "New York");
    }

    // Insert some new records
    insert_record(database, DATABASE_SIZE, "Jane", 30, "London");
    insert_record(database, DATABASE_SIZE, "Bob", 40, "Paris");

    // Search for a record
    int record_found = search_record(database, DATABASE_SIZE, "Jane");
    if (record_found != -1) {
        printf("Found record at index %d\n", record_found);
    } else {
        printf("Record not found\n");
    }

    // Display all records
    display_records(database, DATABASE_SIZE);

    return 0;
}