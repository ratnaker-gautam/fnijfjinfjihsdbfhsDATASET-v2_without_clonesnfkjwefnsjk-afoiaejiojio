//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of each record in the database
typedef struct {
    int id;
    char name[20];
    int age;
    float salary;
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
void add_record(Database* db, Record record) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    db->records[db->num_records++] = record;
}

// Function to search for a record in the database by ID
Record* search_record_by_id(Database* db, int id) {
    for (int i = 0; i < db->num_records; i++) {
        if (db->records[i].id == id) {
            return &db->records[i];
        }
    }
    return NULL;
}

// Function to print all records in the database
void print_records(Database* db) {
    printf("ID\tName\tAge\tSalary\n");
    for (int i = 0; i < db->num_records; i++) {
        printf("%d\t%s\t%d\t%.2f\n", db->records[i].id, db->records[i].name, db->records[i].age, db->records[i].salary);
    }
}

int main() {
    Database db;
    init_database(&db);

    // Add some records to the database
    add_record(&db, (Record){1, "John", 25, 50000.00});
    add_record(&db, (Record){2, "Jane", 30, 60000.00});
    add_record(&db, (Record){3, "Bob", 40, 70000.00});

    // Print all records in the database
    print_records(&db);

    // Search for a record by ID
    Record* record = search_record_by_id(&db, 2);
    if (record!= NULL) {
        printf("Found record with ID %d:\n", record->id);
        printf("Name: %s\n", record->name);
        printf("Age: %d\n", record->age);
        printf("Salary: $.2f\n", record->salary);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}