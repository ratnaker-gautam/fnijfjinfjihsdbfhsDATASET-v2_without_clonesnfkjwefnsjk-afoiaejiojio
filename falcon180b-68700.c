//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATABASE_SIZE 1000

// Define the structure of a record in the database
typedef struct {
    char *name;
    int age;
    float salary;
} record_t;

// Define the structure of the database
typedef struct {
    int num_records;
    record_t records[MAX_DATABASE_SIZE];
} database_t;

// Function to initialize the database
void init_database(database_t *db) {
    db->num_records = 0;
}

// Function to add a record to the database
void add_record(database_t *db, char *name, int age, float salary) {
    if (db->num_records >= MAX_DATABASE_SIZE) {
        printf("Error: database is full\n");
        return;
    }

    record_t *rec = &db->records[db->num_records];
    rec->name = strdup(name);
    rec->age = age;
    rec->salary = salary;

    db->num_records++;
}

// Function to search for a record in the database by name
int search_record_by_name(database_t *db, char *name) {
    for (int i = 0; i < db->num_records; i++) {
        if (strcmp(db->records[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to print the details of a record
void print_record(record_t *rec) {
    printf("Name: %s\n", rec->name);
    printf("Age: %d\n", rec->age);
    printf("Salary: $%.2f\n", rec->salary);
}

// Function to sort the database by salary in ascending order
void sort_database_by_salary(database_t *db) {
    for (int i = 0; i < db->num_records - 1; i++) {
        for (int j = i + 1; j < db->num_records; j++) {
            if (db->records[j].salary < db->records[i].salary) {
                // Swap the records
                record_t temp = db->records[i];
                db->records[i] = db->records[j];
                db->records[j] = temp;
            }
        }
    }
}

int main() {
    database_t db;
    init_database(&db);

    add_record(&db, "Alice", 25, 50000);
    add_record(&db, "Bob", 30, 60000);
    add_record(&db, "Charlie", 35, 70000);

    sort_database_by_salary(&db);

    int index = search_record_by_name(&db, "Bob");
    if (index!= -1) {
        print_record(&db.records[index]);
    }

    return 0;
}