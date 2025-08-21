//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LEN 256

// Structure to hold the record
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char gender;
    char address[MAX_NAME_LEN];
} Record;

// Structure to hold the database
typedef struct {
    Record records[MAX_RECORDS];
    int num_records;
} Database;

// Function to add a record to the database
void add_record(Database *db, Record record) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Database is full, cannot add more records\n");
        return;
    }
    db->records[db->num_records++] = record;
}

// Function to search for a record in the database
Record *search_record(Database *db, char *name) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return &db->records[i];
        }
    }
    return NULL;
}

// Function to display all records in the database
void display_all_records(Database *db) {
    for (int i = 0; i < db->num_records; i++) {
        printf("Name: %s, Age: %d, Gender: %c, Address: %s\n", db->records[i].name, db->records[i].age, db->records[i].gender, db->records[i].address);
    }
}

// Function to delete a record from the database
void delete_record(Database *db, char *name) {
    int index = -1;
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Record not found\n");
        return;
    }
    for (int i = index; i < db->num_records - 1; i++) {
        db->records[i] = db->records[i + 1];
    }
    db->num_records--;
}

// Function to update a record in the database
void update_record(Database *db, char *name, int age, char gender, char *address) {
    int index = -1;
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Record not found\n");
        return;
    }
    db->records[index].age = age;
    db->records[index].gender = gender;
    strcpy(db->records[index].address, address);
}

int main() {
    // Initialize the database
    Database db;
    db.num_records = 0;

    // Add some records to the database
    Record r1 = {"John", 25, 'M', "123 Main St"};
    Record r2 = {"Jane", 30, 'F', "456 Elm St"};
    add_record(&db, r1);
    add_record(&db, r2);

    // Search for a record in the database
    Record *record = search_record(&db, "John");
    if (record != NULL) {
        printf("Found record: Name: %s, Age: %d, Gender: %c, Address: %s\n", record->name, record->age, record->gender, record->address);
    } else {
        printf("Record not found\n");
    }

    // Display all records in the database
    display_all_records(&db);

    // Delete a record from the database
    delete_record(&db, "Jane");

    // Update a record in the database
    update_record(&db, "John", 30, 'M', "456 Elm St");

    return 0;
}