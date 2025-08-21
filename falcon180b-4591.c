//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define the maximum number of records that can be stored in the database
#define MAX_RECORDS 100

// Define the structure of a record in the database
typedef struct {
    int id;
    char name[50];
    float salary;
} Record;

// Initialize an empty database
void init_database(Record* database) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        database[i].id = -1;
        strcpy(database[i].name, "");
        database[i].salary = 0.0;
    }
}

// Add a new record to the database
bool add_record(Record* database, int id, char* name, float salary) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == -1) {
            database[i].id = id;
            strcpy(database[i].name, name);
            database[i].salary = salary;
            return true;
        }
    }
    return false;
}

// Search for a record in the database by ID
Record* search_record(Record* database, int id) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id == id) {
            return &database[i];
        }
    }
    return NULL;
}

// Print all records in the database
void print_records(Record* database) {
    int i;
    for (i = 0; i < MAX_RECORDS; i++) {
        if (database[i].id!= -1) {
            printf("ID: %d, Name: %s, Salary: %.2f\n", database[i].id, database[i].name, database[i].salary);
        }
    }
}

int main() {
    Record database[MAX_RECORDS];
    init_database(database);

    add_record(database, 1, "John Doe", 50000.00);
    add_record(database, 2, "Jane Smith", 60000.00);

    print_records(database);

    Record* record = search_record(database, 1);
    if (record!= NULL) {
        printf("Record found: ID = %d, Name = %s, Salary = %.2f\n", record->id, record->name, record->salary);
    } else {
        printf("Record not found.\n");
    }

    return 0;
}