//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the structure of a record
typedef struct {
    int id;
    char name[20];
    char address[50];
    int age;
} Record;

// Define the database
Record database[MAX_RECORDS];

// Initialize the database
void init_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        database[i].id = 0;
        strcpy(database[i].name, "");
        strcpy(database[i].address, "");
        database[i].age = 0;
    }
}

// Add a record to the database
void add_record(Record record) {
    int id = record.id;
    if (id < 0 || id >= MAX_RECORDS) {
        printf("Invalid ID: %d\n", id);
        return;
    }

    database[id] = record;
}

// Get a record from the database
Record get_record(int id) {
    if (id < 0 || id >= MAX_RECORDS) {
        printf("Invalid ID: %d\n", id);
        return;
    }

    return database[id];
}

// Delete a record from the database
void delete_record(int id) {
    if (id < 0 || id >= MAX_RECORDS) {
        printf("Invalid ID: %d\n", id);
        return;
    }

    database[id].id = 0;
    strcpy(database[id].name, "");
    strcpy(database[id].address, "");
    database[id].age = 0;
}

// Print the database
void print_database() {
    printf("ID\tName\tAddress\tAge\n");
    for (int i = 0; i < MAX_RECORDS; i++) {
        Record record = database[i];
        printf("%d\t%s\t%s\t%d\n", record.id, record.name, record.address, record.age);
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Add some records to the database
    Record record1 = {1, "John Doe", "123 Main Street", 30};
    add_record(record1);
    Record record2 = {2, "Jane Doe", "456 Elm Street", 35};
    add_record(record2);

    // Get a record from the database
    Record record3 = get_record(1);
    printf("Record with ID 1: %s\n", record3.name);

    // Delete a record from the database
    delete_record(2);

    // Print the database
    print_database();

    return 0;
}