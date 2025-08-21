//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the maximum number of indexes
#define MAX_INDEXES 10

// Define the structure of a record
typedef struct {
    int id;
    char name[MAX_RECORD_LENGTH];
    char address[MAX_RECORD_LENGTH];
    char phone[MAX_RECORD_LENGTH];
} Record;

// Define the structure of an index
typedef struct {
    char name[MAX_INDEXES];
    int *values;
    int num_values;
} Index;

// Define the database
Record records[MAX_RECORDS];
int num_records = 0;

// Define the indexes
Index indexes[MAX_INDEXES];
int num_indexes = 0;

// Function to create a new record
void create_record(int id, char *name, char *address, char *phone) {
    // Check if the database is full
    if (num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }

    // Create a new record
    Record record;
    record.id = id;
    strcpy(record.name, name);
    strcpy(record.address, address);
    strcpy(record.phone, phone);

    // Add the record to the database
    records[num_records] = record;
    num_records++;
}

// Function to create a new index
void create_index(char *name, int *values, int num_values) {
    // Check if the number of indexes is full
    if (num_indexes >= MAX_INDEXES) {
        printf("Error: Number of indexes is full.\n");
        return;
    }

    // Create a new index
    Index index;
    strcpy(index.name, name);
    index.values = values;
    index.num_values = num_values;

    // Add the index to the database
    indexes[num_indexes] = index;
    num_indexes++;
}

// Function to search for a record using an index
int *search_index(char *name, int value) {
    // Find the index with the given name
    for (int i = 0; i < num_indexes; i++) {
        if (strcmp(indexes[i].name, name) == 0) {
            // Find the value in the index
            for (int j = 0; j < indexes[i].num_values; j++) {
                if (indexes[i].values[j] == value) {
                    // Return the pointer to the value
                    return &indexes[i].values[j];
                }
            }
        }
    }

    // Return NULL if the value is not found
    return NULL;
}

// Function to print the database
void print_database() {
    // Print the header
    printf("%-10s %-20s %-20s %-20s\n", "ID", "Name", "Address", "Phone");

    // Print the records
    for (int i = 0; i < num_records; i++) {
        printf("%-10d %-20s %-20s %-20s\n", records[i].id, records[i].name, records[i].address, records[i].phone);
    }
}

// Main function
int main() {
    // Create some records
    create_record(1, "John Doe", "123 Main Street", "555-1212");
    create_record(2, "Jane Doe", "456 Elm Street", "555-1213");
    create_record(3, "John Smith", "789 Oak Street", "555-1214");
    create_record(4, "Jane Smith", "1011 Pine Street", "555-1215");

    // Create some indexes
    int id_values[] = {1, 2, 3, 4};
    create_index("id", id_values, 4);

    char *name_values[] = {"John Doe", "Jane Doe", "John Smith", "Jane Smith"};
    create_index("name", name_values, 4);

    // Search for a record using an index
    int *id_value = search_index("id", 3);
    if (id_value != NULL) {
        printf("Found record with ID %d:\n", *id_value);
    } else {
        printf("Record not found.\n");
    }

    // Print the database
    print_database();

    return 0;
}