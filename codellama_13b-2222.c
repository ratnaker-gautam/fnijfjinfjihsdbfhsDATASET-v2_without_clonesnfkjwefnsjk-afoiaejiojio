//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: accurate
// Database simulation example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a record in the database
struct Record {
    int id;
    char name[30];
    char email[50];
    int age;
};

// Function to add a new record to the database
void addRecord(struct Record *database, int size, struct Record newRecord) {
    if (size < 100) {
        database[size] = newRecord;
        size++;
    } else {
        printf("Database is full.\n");
    }
}

// Function to search for a record in the database
void searchRecord(struct Record *database, int size, int id) {
    for (int i = 0; i < size; i++) {
        if (database[i].id == id) {
            printf("Record found: %s %s (%d)\n", database[i].name, database[i].email, database[i].age);
            return;
        }
    }
    printf("Record not found.\n");
}

// Function to update a record in the database
void updateRecord(struct Record *database, int size, int id, struct Record newRecord) {
    for (int i = 0; i < size; i++) {
        if (database[i].id == id) {
            database[i] = newRecord;
            return;
        }
    }
    printf("Record not found.\n");
}

// Function to delete a record from the database
void deleteRecord(struct Record *database, int size, int id) {
    for (int i = 0; i < size; i++) {
        if (database[i].id == id) {
            database[i] = database[size - 1];
            size--;
            return;
        }
    }
    printf("Record not found.\n");
}

// Main function
int main() {
    // Create an array to store the records
    struct Record database[100];
    int size = 0;

    // Add some records to the database
    addRecord(database, size, (struct Record){1, "John", "john@example.com", 25});
    addRecord(database, size, (struct Record){2, "Jane", "jane@example.com", 30});
    addRecord(database, size, (struct Record){3, "Bob", "bob@example.com", 40});

    // Search for a record in the database
    searchRecord(database, size, 2);

    // Update a record in the database
    updateRecord(database, size, 2, (struct Record){2, "Jane Doe", "jane.doe@example.com", 35});

    // Delete a record from the database
    deleteRecord(database, size, 1);

    return 0;
}