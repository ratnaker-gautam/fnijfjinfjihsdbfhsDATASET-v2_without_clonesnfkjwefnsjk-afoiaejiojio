//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database.
#define MAX_RECORDS 100

// Define the structure of a record.
typedef struct {
    int id;
    char name[50];
    int age;
} record;

// Define the database.
record database[MAX_RECORDS];

// Initialize the database.
void init_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = 0;
        strcpy(database[i].name, "");
        database[i].age = 0;
    }
}

// Add a record to the database.
void add_record(int id, char *name, int age) {
    // Find the first empty slot in the database.
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == 0) {
            break;
        }
    }

    // If there are no empty slots, print an error message and return.
    if (i == MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Add the record to the database.
    database[i].id = id;
    strcpy(database[i].name, name);
    database[i].age = age;
}

// Delete a record from the database.
void delete_record(int id) {
    // Find the record with the given ID.
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == id) {
            break;
        }
    }

    // If the record was not found, print an error message and return.
    if (i == MAX_RECORDS) {
        printf("Error: Record not found.\n");
        return;
    }

    // Delete the record.
    database[i].id = 0;
    strcpy(database[i].name, "");
    database[i].age = 0;
}

// Print the database.
void print_database() {
    printf("ID\tName\tAge\n");
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id != 0) {
            printf("%d\t%s\t%d\n", database[i].id, database[i].name, database[i].age);
        }
    }
}

// Main function.
int main() {
    // Initialize the database.
    init_database();

    // Add some records to the database.
    add_record(1, "John Doe", 30);
    add_record(2, "Jane Smith", 25);
    add_record(3, "Bill Jones", 40);

    // Print the database.
    print_database();

    // Delete a record from the database.
    delete_record(2);

    // Print the database again.
    print_database();

    return 0;
}