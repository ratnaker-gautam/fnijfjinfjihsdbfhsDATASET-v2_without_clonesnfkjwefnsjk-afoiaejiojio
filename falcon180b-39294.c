//Falcon-180B DATASET v1.0 Category: Database querying ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of records in the database
#define MAX_RECORDS 1000

// Define the structure of a record in the database
typedef struct {
    int id;
    char name[20];
    char address[50];
    int age;
} Record;

// Define the structure of the database
typedef struct {
    Record records[MAX_RECORDS];
    int num_records;
} Database;

// Function to initialize the database
void init_database(Database *db) {
    memset(db->records, 0, sizeof(db->records));
    db->num_records = 0;
}

// Function to add a record to the database
void add_record(Database *db, int id, char *name, char *address, int age) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Error: database is full\n");
        return;
    }

    Record *r = &db->records[db->num_records];
    r->id = id;
    strcpy(r->name, name);
    strcpy(r->address, address);
    r->age = age;

    db->num_records++;
}

// Function to query the database for records that match a certain criteria
int query_database(Database *db, int criteria) {
    int count = 0;
    for (int i = 0; i < db->num_records; i++) {
        Record *r = &db->records[i];
        if (r->age == criteria) {
            printf("ID: %d, Name: %s, Address: %s\n", r->id, r->name, r->address);
            count++;
        }
    }
    return count;
}

int main() {
    Database db;
    init_database(&db);

    // Add some records to the database
    add_record(&db, 1, "John Doe", "123 Main St", 25);
    add_record(&db, 2, "Jane Smith", "456 Elm St", 30);
    add_record(&db, 3, "Bob Johnson", "789 Maple St", 40);

    // Query the database for records where the age is 30
    int count = query_database(&db, 30);
    printf("Number of records found: %d\n", count);

    return 0;
}