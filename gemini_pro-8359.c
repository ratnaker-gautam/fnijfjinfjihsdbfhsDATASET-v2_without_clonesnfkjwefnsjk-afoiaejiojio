//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: thoughtful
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
} record;

// Define the database
record database[MAX_RECORDS];

// Initialize the database
void init_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = 0;
        strcpy(database[i].name, "");
        database[i].age = 0;
    }
}

// Insert a record into the database
void insert_record(int id, char *name, int age) {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == 0) {
            database[i].id = id;
            strcpy(database[i].name, name);
            database[i].age = age;
            break;
        }
    }
}

// Print the database
void print_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id != 0) {
            printf("ID: %d, Name: %s, Age: %d\n", database[i].id, database[i].name, database[i].age);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Insert some records into the database
    insert_record(1, "John Doe", 30);
    insert_record(2, "Jane Doe", 25);
    insert_record(3, "John Smith", 40);

    // Print the database
    print_database();

    return 0;
}