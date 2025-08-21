//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: inquisitive
/*
 * C Database Simulation Example Program
 *
 * This program simulates a database with a simple inquisitive interface.
 * It allows users to perform CRUD operations on a collection of records.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 10
#define MAX_FIELD_SIZE 100

/* Record structure */
typedef struct {
    char id[MAX_FIELD_SIZE];
    char name[MAX_FIELD_SIZE];
    char address[MAX_FIELD_SIZE];
    char phone[MAX_FIELD_SIZE];
    char email[MAX_FIELD_SIZE];
} Record;

/* Database structure */
typedef struct {
    Record records[MAX_RECORDS];
    int num_records;
} Database;

/* Initialize database */
void init_database(Database *db) {
    db->num_records = 0;
    for (int i = 0; i < MAX_RECORDS; i++) {
        strcpy(db->records[i].id, "");
        strcpy(db->records[i].name, "");
        strcpy(db->records[i].address, "");
        strcpy(db->records[i].phone, "");
        strcpy(db->records[i].email, "");
    }
}

/* Add record to database */
void add_record(Database *db, Record *record) {
    if (db->num_records >= MAX_RECORDS) {
        printf("Database is full.\n");
        return;
    }
    strcpy(db->records[db->num_records].id, record->id);
    strcpy(db->records[db->num_records].name, record->name);
    strcpy(db->records[db->num_records].address, record->address);
    strcpy(db->records[db->num_records].phone, record->phone);
    strcpy(db->records[db->num_records].email, record->email);
    db->num_records++;
}

/* Remove record from database */
void remove_record(Database *db, char *id) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].id, id) == 0) {
            for (int j = i; j < db->num_records - 1; j++) {
                strcpy(db->records[j].id, db->records[j + 1].id);
                strcpy(db->records[j].name, db->records[j + 1].name);
                strcpy(db->records[j].address, db->records[j + 1].address);
                strcpy(db->records[j].phone, db->records[j + 1].phone);
                strcpy(db->records[j].email, db->records[j + 1].email);
            }
            db->num_records--;
            break;
        }
    }
}

/* Find record in database */
Record *find_record(Database *db, char *id) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].id, id) == 0) {
            return &db->records[i];
        }
    }
    return NULL;
}

/* Update record in database */
void update_record(Database *db, Record *record) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].id, record->id) == 0) {
            strcpy(db->records[i].name, record->name);
            strcpy(db->records[i].address, record->address);
            strcpy(db->records[i].phone, record->phone);
            strcpy(db->records[i].email, record->email);
            break;
        }
    }
}

/* Print record */
void print_record(Record *record) {
    printf("ID: %s\n", record->id);
    printf("Name: %s\n", record->name);
    printf("Address: %s\n", record->address);
    printf("Phone: %s\n", record->phone);
    printf("Email: %s\n", record->email);
}

/* Print all records */
void print_all_records(Database *db) {
    for (int i = 0; i < db->num_records; i++) {
        print_record(&db->records[i]);
    }
}

int main() {
    Database db;
    init_database(&db);

    // Add records
    Record record1 = {"1", "John Doe", "123 Main St", "555-1234", "johndoe@example.com"};
    add_record(&db, &record1);
    Record record2 = {"2", "Jane Doe", "456 Elm St", "555-5678", "janedoe@example.com"};
    add_record(&db, &record2);
    Record record3 = {"3", "Bob Smith", "789 Oak St", "555-9012", "bobsmith@example.com"};
    add_record(&db, &record3);

    // Remove record
    remove_record(&db, "2");

    // Find record
    Record *record = find_record(&db, "1");
    if (record) {
        printf("Found record: ");
        print_record(record);
    }

    // Update record
    Record record4 = {"1", "Jane Doe", "456 Elm St", "555-5678", "janedoe@example.com"};
    update_record(&db, &record4);

    // Print all records
    print_all_records(&db);

    return 0;
}