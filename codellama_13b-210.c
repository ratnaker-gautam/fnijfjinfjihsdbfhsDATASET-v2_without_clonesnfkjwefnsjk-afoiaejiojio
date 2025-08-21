//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: Ken Thompson
// Ken Thompson-style database querying program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the structure of a database record
typedef struct {
    char name[20];
    char email[50];
    int age;
} Record;

// Define the database
Record database[100];

// Function to search for a record by name
int search_by_name(char *name) {
    int i;
    for (i = 0; i < 100; i++) {
        if (strcmp(database[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for a record by age
int search_by_age(int age) {
    int i;
    for (i = 0; i < 100; i++) {
        if (database[i].age == age) {
            return i;
        }
    }
    return -1;
}

// Function to add a new record to the database
void add_record(Record *record) {
    int i;
    for (i = 0; i < 100; i++) {
        if (database[i].name[0] == '\0') {
            strcpy(database[i].name, record->name);
            strcpy(database[i].email, record->email);
            database[i].age = record->age;
            return;
        }
    }
    printf("Database is full, cannot add record.\n");
}

// Function to update a record in the database
void update_record(int index, Record *record) {
    if (index >= 0 && index < 100) {
        strcpy(database[index].name, record->name);
        strcpy(database[index].email, record->email);
        database[index].age = record->age;
    } else {
        printf("Index out of bounds, cannot update record.\n");
    }
}

// Function to delete a record from the database
void delete_record(int index) {
    if (index >= 0 && index < 100) {
        strcpy(database[index].name, "\0");
        strcpy(database[index].email, "\0");
        database[index].age = 0;
    } else {
        printf("Index out of bounds, cannot delete record.\n");
    }
}

// Main program
int main() {
    // Initialize the database
    int i;
    for (i = 0; i < 100; i++) {
        strcpy(database[i].name, "\0");
        strcpy(database[i].email, "\0");
        database[i].age = 0;
    }

    // Add some sample records
    Record record1;
    strcpy(record1.name, "John Doe");
    strcpy(record1.email, "johndoe@example.com");
    record1.age = 30;
    add_record(&record1);

    Record record2;
    strcpy(record2.name, "Jane Doe");
    strcpy(record2.email, "janedoe@example.com");
    record2.age = 25;
    add_record(&record2);

    // Search for records
    printf("Searching for record by name...\n");
    int index = search_by_name("John Doe");
    if (index >= 0) {
        printf("Found record at index %d.\n", index);
    } else {
        printf("Record not found.\n");
    }

    printf("Searching for record by age...\n");
    index = search_by_age(30);
    if (index >= 0) {
        printf("Found record at index %d.\n", index);
    } else {
        printf("Record not found.\n");
    }

    // Update a record
    Record record3;
    strcpy(record3.name, "John Doe");
    strcpy(record3.email, "johndoe@example.com");
    record3.age = 35;
    update_record(0, &record3);
    printf("Updated record at index 0.\n");

    // Delete a record
    delete_record(0);
    printf("Deleted record at index 0.\n");

    return 0;
}