//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the structure of a record
typedef struct {
    char name[MAX_RECORD_LENGTH];
    int age;
    float salary;
} record;

// Define the database
record database[MAX_RECORDS];

// Initialize the database
void initialize_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        strcpy(database[i].name, "");
        database[i].age = 0;
        database[i].salary = 0.0;
    }
}

// Insert a record into the database
void insert_record(char *name, int age, float salary) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, "") == 0) {
            strcpy(database[i].name, name);
            database[i].age = age;
            database[i].salary = salary;
            break;
        }
    }
}

// Delete a record from the database
void delete_record(char *name) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, name) == 0) {
            strcpy(database[i].name, "");
            database[i].age = 0;
            database[i].salary = 0.0;
            break;
        }
    }
}

// Update a record in the database
void update_record(char *name, int age, float salary) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, name) == 0) {
            database[i].age = age;
            database[i].salary = salary;
            break;
        }
    }
}

// Print the database
void print_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(database[i].name, "") != 0) {
            printf("%s, %d, %.2f\n", database[i].name, database[i].age, database[i].salary);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    initialize_database();

    // Insert some records into the database
    insert_record("John", 30, 50000.0);
    insert_record("Mary", 25, 40000.0);
    insert_record("Bob", 40, 60000.0);

    // Print the database
    printf("The database:\n");
    print_database();

    // Delete a record from the database
    delete_record("John");

    // Print the database
    printf("\nThe database after deleting John:\n");
    print_database();

    // Update a record in the database
    update_record("Mary", 30, 50000.0);

    // Print the database
    printf("\nThe database after updating Mary:\n");
    print_database();

    return 0;
}