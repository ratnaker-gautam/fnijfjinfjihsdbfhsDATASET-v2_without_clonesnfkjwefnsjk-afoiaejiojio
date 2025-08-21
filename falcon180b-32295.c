//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 1000

// Define the structure of a record in the database
typedef struct {
    int id;
    char name[50];
    char address[100];
    int phone_number;
} Record;

// Define the structure of the database
typedef struct {
    Record records[MAX_RECORDS];
    int num_records;
} Database;

// Function to initialize the database
void init_database(Database* db) {
    db->num_records = 0;
}

// Function to add a record to the database
void add_record(Database* db, Record* rec) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    db->records[db->num_records++] = *rec;
}

// Function to search for a record in the database by ID
Record* search_by_id(Database* db, int id) {
    for (int i = 0; i < db->num_records; i++) {
        if (db->records[i].id == id) {
            return &db->records[i];
        }
    }
    return NULL;
}

// Function to display all records in the database
void display_records(Database* db) {
    printf("ID\tName\tAddress\tPhone Number\n");
    for (int i = 0; i < db->num_records; i++) {
        printf("%d\t%s\t%s\t%d\n", db->records[i].id, db->records[i].name, db->records[i].address, db->records[i].phone_number);
    }
}

// Main function
int main() {
    // Initialize the database
    Database db;
    init_database(&db);

    // Add some records to the database
    Record rec1 = {1, "John Doe", "123 Main St.", 5551234};
    Record rec2 = {2, "Jane Smith", "456 Elm St.", 5555678};
    add_record(&db, &rec1);
    add_record(&db, &rec2);

    // Display all records in the database
    display_records(&db);

    // Search for a record by ID
    Record* found_rec = search_by_id(&db, 1);
    if (found_rec!= NULL) {
        printf("Found record with ID %d:\n", found_rec->id);
        printf("Name: %s\n", found_rec->name);
        printf("Address: %s\n", found_rec->address);
        printf("Phone number: %d\n", found_rec->phone_number);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}