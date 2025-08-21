//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 100

// Define the maximum length of a field
#define MAX_FIELD_LENGTH 50

// Define the structure of a record
typedef struct {
    char name[MAX_FIELD_LENGTH];
    int age;
    char address[MAX_FIELD_LENGTH];
} Record;

// Define the structure of the database
typedef struct {
    Record records[MAX_RECORDS];
    int num_records;
} Database;

// Create a new database
Database *create_database() {
    Database *db = malloc(sizeof(Database));
    if (db == NULL) {
        return NULL;
    }

    db->num_records = 0;

    return db;
}

// Destroy a database
void destroy_database(Database *db) {
    free(db);
}

// Add a record to the database
int add_record(Database *db, Record *record) {
    if (db->num_records >= MAX_RECORDS) {
        return -1;
    }

    db->records[db->num_records++] = *record;

    return 0;
}

// Get a record from the database by index
Record *get_record(Database *db, int index) {
    if (index < 0 || index >= db->num_records) {
        return NULL;
    }

    return &db->records[index];
}

// Update a record in the database by index
int update_record(Database *db, int index, Record *record) {
    if (index < 0 || index >= db->num_records) {
        return -1;
    }

    db->records[index] = *record;

    return 0;
}

// Delete a record from the database by index
int delete_record(Database *db, int index) {
    if (index < 0 || index >= db->num_records) {
        return -1;
    }

    // Shift the records after the deleted record to the left
    for (int i = index + 1; i < db->num_records; i++) {
        db->records[i - 1] = db->records[i];
    }

    // Decrement the number of records
    db->num_records--;

    return 0;
}

// Print the database
void print_database(Database *db) {
    printf("Database:\n");
    for (int i = 0; i < db->num_records; i++) {
        Record *record = get_record(db, i);
        printf("%s, %d, %s\n", record->name, record->age, record->address);
    }
}

// Main function
int main() {
    // Create a new database
    Database *db = create_database();
    if (db == NULL) {
        return 1;
    }

    // Add some records to the database
    Record record1 = {"John Smith", 30, "123 Main Street"};
    add_record(db, &record1);

    Record record2 = {"Jane Doe", 25, "456 Elm Street"};
    add_record(db, &record2);

    // Print the database
    print_database(db);

    // Update a record in the database
    Record updated_record = {"John Smith", 31, "123 Main Street"};
    update_record(db, 0, &updated_record);

    // Print the database
    print_database(db);

    // Delete a record from the database
    delete_record(db, 1);

    // Print the database
    print_database(db);

    // Destroy the database
    destroy_database(db);

    return 0;
}