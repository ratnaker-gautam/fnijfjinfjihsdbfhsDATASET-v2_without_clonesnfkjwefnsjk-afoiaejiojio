//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a record
#define MAX_RECORD_LENGTH 100

// Define the maximum number of indexes
#define MAX_INDEXES 10

// Create a structure to represent a record in the database
typedef struct {
    int id;
    char name[MAX_RECORD_LENGTH];
    char address[MAX_RECORD_LENGTH];
    char phone[MAX_RECORD_LENGTH];
} Record;

// Create a structure to represent an index
typedef struct {
    char field_name[MAX_RECORD_LENGTH];
    int *offsets;
    int num_offsets;
} Index;

// Create an array of records to represent the database
Record records[MAX_RECORDS];

// Create an array of indexes to represent the indexes on the database
Index indexes[MAX_INDEXES];

// Initialize the database with some sample data
void initialize_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        records[i].id = i + 1;
        sprintf(records[i].name, "Name %d", i + 1);
        sprintf(records[i].address, "Address %d", i + 1);
        sprintf(records[i].phone, "Phone %d", i + 1);
    }
}

// Create an index on the specified field
void create_index(char *field_name) {
    // Find the index with the specified field name
    Index *index = NULL;
    for (int i = 0; i < MAX_INDEXES; i++) {
        if (strcmp(indexes[i].field_name, field_name) == 0) {
            index = &indexes[i];
            break;
        }
    }

    // If the index does not exist, create it
    if (index == NULL) {
        index = &indexes[0];
        strcpy(index->field_name, field_name);
        index->offsets = malloc(sizeof(int) * MAX_RECORDS);
        index->num_offsets = 0;
    }

    // Add the offsets of the records with the specified field value to the index
    for (int i = 0; i < MAX_RECORDS; i++) {
        if (strcmp(records[i].name, field_name) == 0) {
            index->offsets[index->num_offsets++] = i;
        }
    }
}

// Search the database for records with the specified field value
void search_database(char *field_name, char *field_value) {
    // Find the index with the specified field name
    Index *index = NULL;
    for (int i = 0; i < MAX_INDEXES; i++) {
        if (strcmp(indexes[i].field_name, field_name) == 0) {
            index = &indexes[i];
            break;
        }
    }

    // If the index does not exist, create it
    if (index == NULL) {
        create_index(field_name);
        index = &indexes[0];
    }

    // Search the index for the records with the specified field value
    for (int i = 0; i < index->num_offsets; i++) {
        if (strcmp(records[index->offsets[i]].name, field_value) == 0) {
            // Print the record
            printf("Record %d: %s\n", records[index->offsets[i]].id, records[index->offsets[i]].name);
        }
    }
}

// Print the database
void print_database() {
    for (int i = 0; i < MAX_RECORDS; i++) {
        printf("Record %d: %s\n", records[i].id, records[i].name);
    }
}

// Main function
int main() {
    // Initialize the database
    initialize_database();

    // Create an index on the name field
    create_index("name");

    // Search the database for records with the name "Name 1"
    search_database("name", "Name 1");

    // Print the database
    print_database();

    return 0;
}