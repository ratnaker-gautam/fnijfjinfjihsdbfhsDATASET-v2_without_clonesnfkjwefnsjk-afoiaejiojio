//Code Llama-13B DATASET v1.0 Category: Database Indexing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the size of the array
#define SIZE 100

// Define the structure for a record
typedef struct {
    int id;
    char name[50];
    char email[50];
} Record;

// Function to insert a new record
void insertRecord(Record *records, int *count, int id, char *name, char *email) {
    // Check if the record already exists
    for (int i = 0; i < *count; i++) {
        if (records[i].id == id) {
            printf("Record already exists.\n");
            return;
        }
    }

    // Insert the new record
    records[*count].id = id;
    strcpy(records[*count].name, name);
    strcpy(records[*count].email, email);
    *count += 1;
}

// Function to search for a record
void searchRecord(Record *records, int count, int id) {
    // Search for the record
    for (int i = 0; i < count; i++) {
        if (records[i].id == id) {
            printf("Found record: %d %s %s\n", records[i].id, records[i].name, records[i].email);
            return;
        }
    }

    // If the record is not found
    printf("Record not found.\n");
}

// Function to delete a record
void deleteRecord(Record *records, int *count, int id) {
    // Check if the record exists
    for (int i = 0; i < *count; i++) {
        if (records[i].id == id) {
            // Delete the record
            for (int j = i; j < *count - 1; j++) {
                records[j] = records[j + 1];
            }
            *count -= 1;
            return;
        }
    }

    // If the record is not found
    printf("Record not found.\n");
}

int main() {
    // Initialize the records array
    Record records[SIZE];
    int count = 0;

    // Insert records
    insertRecord(records, &count, 1, "John", "john@example.com");
    insertRecord(records, &count, 2, "Jane", "jane@example.com");
    insertRecord(records, &count, 3, "Bob", "bob@example.com");

    // Search for a record
    searchRecord(records, count, 2);

    // Delete a record
    deleteRecord(records, &count, 2);

    // Search for a record again
    searchRecord(records, count, 2);

    return 0;
}