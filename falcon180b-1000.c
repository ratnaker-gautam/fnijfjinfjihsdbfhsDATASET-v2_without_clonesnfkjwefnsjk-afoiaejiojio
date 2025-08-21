//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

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
    for (int i = 0; i < MAX_RECORDS; i++) {
        db->records[i].id = -1;
        strcpy(db->records[i].name, "");
        strcpy(db->records[i].address, "");
        db->records[i].phone_number = -1;
    }
}

// Function to add a record to the database
void add_record(Database* db, int id, const char* name, const char* address, int phone_number) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Error: Database is full.\n");
        return;
    }
    Record* new_record = &(db->records[db->num_records]);
    new_record->id = id;
    strcpy(new_record->name, name);
    strcpy(new_record->address, address);
    new_record->phone_number = phone_number;
    db->num_records++;
}

// Function to delete a record from the database
void delete_record(Database* db, int id) {
    for (int i = 0; i < db->num_records; i++) {
        if (db->records[i].id == id) {
            db->records[i].id = -1;
            strcpy(db->records[i].name, "");
            strcpy(db->records[i].address, "");
            db->records[i].phone_number = -1;
            db->num_records--;
            return;
        }
    }
    printf("Error: Record not found.\n");
}

// Function to search for a record in the database
void search_record(Database* db, int id) {
    for (int i = 0; i < db->num_records; i++) {
        if (db->records[i].id == id) {
            printf("ID: %d\nName: %s\nAddress: %s\nPhone number: %d\n", db->records[i].id, db->records[i].name, db->records[i].address, db->records[i].phone_number);
            return;
        }
    }
    printf("Error: Record not found.\n");
}

// Function to display all records in the database
void display_records(Database* db) {
    printf("ID\tName\tAddress\tPhone number\n");
    for (int i = 0; i < db->num_records; i++) {
        printf("%d\t%s\t%s\t%d\n", db->records[i].id, db->records[i].name, db->records[i].address, db->records[i].phone_number);
    }
}

int main() {
    Database db;
    init_database(&db);
    add_record(&db, 1, "John Doe", "123 Main St.", 5551234);
    add_record(&db, 2, "Jane Smith", "456 Elm St.", 5555678);
    display_records(&db);
    search_record(&db, 1);
    delete_record(&db, 2);
    display_records(&db);
    return 0;
}