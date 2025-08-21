//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 1000
#define MAX_FIELD_LENGTH 50

// Struct to represent a record in the database
typedef struct {
    char fields[MAX_FIELD_LENGTH][MAX_FIELD_LENGTH];
    int record_id;
} Record;

// Struct to represent the database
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
    db->records[db->num_records++] = record;
}

// Function to search for a record by ID
Record* search_record(Database* db, int record_id) {
    for (int i = 0; i < db->num_records; i++) {
        if (db->records[i].record_id == record_id) {
            return &db->records[i];
        }
    }
    return NULL;
}

// Function to display a record
void display_record(Record* record) {
    for (int i = 0; i < MAX_FIELD_LENGTH; i++) {
        printf("%s\t", record->fields[i]);
    }
    printf("\n");
}

// Function to display all records in the database
void display_database(Database* db) {
    for (int i = 0; i < db->num_records; i++) {
        display_record(&db->records[i]);
    }
}

int main() {
    Database db;
    init_database(&db);

    add_record(&db, (Record){{"John", "Doe", "25"}, 1});
    add_record(&db, (Record){{"Jane", "Doe", "30"}, 2});
    add_record(&db, (Record){{"Bob", "Smith", "40"}, 3});

    display_database(&db);

    Record* record = search_record(&db, 2);
    if (record!= NULL) {
        display_record(record);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}