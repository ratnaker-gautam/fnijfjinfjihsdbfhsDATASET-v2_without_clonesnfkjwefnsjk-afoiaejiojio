//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_SIZE 50

// Define the structure of a record
typedef struct {
    int id;
    char name[MAX_FIELD_SIZE];
    char address[MAX_FIELD_SIZE];
} Record;

// Define the structure of a database
typedef struct {
    Record records[MAX_RECORDS];
    int num_records;
} Database;

// Function to initialize the database
void init_database(Database *db) {
    db->num_records = 0;
}

// Function to add a record to the database
void add_record(Database *db, Record *rec) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Error: database is full\n");
        return;
    }
    db->records[db->num_records++] = *rec;
}

// Function to search for a record by ID
Record* search_record(Database *db, int id) {
    for (int i = 0; i < db->num_records; i++) {
        if (db->records[i].id == id) {
            return &db->records[i];
        }
    }
    return NULL;
}

// Function to print all records in the database
void print_records(Database *db) {
    printf("ID\tName\tAddress\n");
    for (int i = 0; i < db->num_records; i++) {
        printf("%d\t%s\t%s\n", db->records[i].id, db->records[i].name, db->records[i].address);
    }
}

int main() {
    Database db;
    init_database(&db);

    // Add some records to the database
    Record rec1 = {1, "John Doe", "123 Main St"};
    Record rec2 = {2, "Jane Smith", "456 Elm Ave"};
    add_record(&db, &rec1);
    add_record(&db, &rec2);

    // Search for a record by ID
    Record *found_rec = search_record(&db, 1);
    if (found_rec!= NULL) {
        printf("Found record with ID %d:\n", found_rec->id);
        printf("Name: %s\n", found_rec->name);
        printf("Address: %s\n", found_rec->address);
    } else {
        printf("Record not found\n");
    }

    // Print all records in the database
    print_records(&db);

    return 0;
}