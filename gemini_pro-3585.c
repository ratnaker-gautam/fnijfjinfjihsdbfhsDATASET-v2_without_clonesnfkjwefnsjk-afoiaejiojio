//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    int id;
    char name[50];
    int age;
    float salary;
} record;

// Define the database
record database[MAX_RECORDS];

// Initialize the database
void init_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = 0;
        strcpy(database[i].name, "");
        database[i].age = 0;
        database[i].salary = 0.0;
    }
}

// Insert a record into the database
void insert_record(int id, char *name, int age, float salary) {
    // Find the first empty record
    int i = 0;
    while (database[i].id != 0 && i < MAX_RECORDS) {
        i++;
    }

    // If there is no empty record, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Insert the record into the database
    database[i].id = id;
    strcpy(database[i].name, name);
    database[i].age = age;
    database[i].salary = salary;
}

// Delete a record from the database
void delete_record(int id) {
    // Find the record with the given id
    int i = 0;
    while (database[i].id != id && i < MAX_RECORDS) {
        i++;
    }

    // If the record was not found, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Record not found.\n");
        return;
    }

    // Delete the record from the database
    database[i].id = 0;
    strcpy(database[i].name, "");
    database[i].age = 0;
    database[i].salary = 0.0;
}

// Update a record in the database
void update_record(int id, char *name, int age, float salary) {
    // Find the record with the given id
    int i = 0;
    while (database[i].id != id && i < MAX_RECORDS) {
        i++;
    }

    // If the record was not found, return an error
    if (i == MAX_RECORDS) {
        printf("Error: Record not found.\n");
        return;
    }

    // Update the record in the database
    strcpy(database[i].name, name);
    database[i].age = age;
    database[i].salary = salary;
}

// Print the database
void print_database() {
    printf("Database:\n");
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id != 0) {
            printf("  %d %s %d %f\n", database[i].id, database[i].name, database[i].age, database[i].salary);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Insert some records into the database
    insert_record(1, "John Doe", 30, 50000.0);
    insert_record(2, "Jane Doe", 25, 40000.0);
    insert_record(3, "Peter Parker", 20, 30000.0);

    // Print the database
    print_database();

    // Delete a record from the database
    delete_record(2);

    // Print the database
    print_database();

    // Update a record in the database
    update_record(1, "John Smith", 35, 60000.0);

    // Print the database
    print_database();

    return 0;
}