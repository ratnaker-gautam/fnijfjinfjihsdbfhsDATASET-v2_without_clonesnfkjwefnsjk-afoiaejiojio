//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the database
#define MAX_SIZE 100

// Define the structure of a record in the database
typedef struct {
    char name[50];
    int age;
    char address[100];
} Record;

// Define the structure of the database
typedef struct {
    Record records[MAX_SIZE];
    int size;
} Database;

// Function to add a record to the database
void addRecord(Database* db, char* name, int age, char* address) {
    if (db->size >= MAX_SIZE) {
        printf("Error: Database is full.\n");
        return;
    }

    // Add the record to the database
    strcpy(db->records[db->size].name, name);
    db->records[db->size].age = age;
    strcpy(db->records[db->size].address, address);

    // Increment the size of the database
    db->size++;
}

// Function to search for a record in the database
int searchRecord(Database* db, char* name) {
    for (int i = 0; i < db->size; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return i;
        }
    }

    return -1; // Record not found
}

// Function to display all records in the database
void displayRecords(Database* db) {
    printf("Name\tAge\tAddress\n");

    for (int i = 0; i < db->size; i++) {
        printf("%s\t%d\t%s\n", db->records[i].name, db->records[i].age, db->records[i].address);
    }
}

// Main function
int main() {
    // Initialize the database
    Database db;
    db.size = 0;

    // Add some records to the database
    addRecord(&db, "John Doe", 25, "123 Main St.");
    addRecord(&db, "Jane Smith", 30, "456 Elm St.");
    addRecord(&db, "Bob Johnson", 40, "789 Oak St.");

    // Display all records in the database
    displayRecords(&db);

    // Search for a record in the database
    int index = searchRecord(&db, "Jane Smith");

    if (index == -1) {
        printf("Record not found.\n");
    } else {
        printf("Record found at index %d.\n", index);
    }

    return 0;
}