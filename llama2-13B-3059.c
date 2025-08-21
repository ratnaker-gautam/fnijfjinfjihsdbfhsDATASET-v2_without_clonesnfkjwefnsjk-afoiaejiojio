//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DB_SIZE 100
#define RECORD_SIZE 50

// Structure to hold a single record
typedef struct {
    char name[RECORD_SIZE];
    int age;
    float salary;
} record_t;

// Function to insert a record into the database
void insert_record(record_t *db, int size, char *name, int age, float salary) {
    int i = 0;
    for (i = 0; i < size; i++) {
        if (db[i].name[0] == '\0') {
            break;
        }
    }
    if (i == size) {
        printf("Database is full, cannot insert new record\n");
        return;
    }
    strcpy(db[i].name, name);
    db[i].age = age;
    db[i].salary = salary;
}

// Function to search for a record in the database
record_t *search_record(record_t *db, int size, char *name) {
    int i = 0;
    for (i = 0; i < size; i++) {
        if (strcmp(db[i].name, name) == 0) {
            return &db[i];
        }
    }
    return NULL;
}

// Function to update a record in the database
void update_record(record_t *db, int size, char *name, int age, float salary) {
    record_t *found = search_record(db, size, name);
    if (found != NULL) {
        found->age = age;
        found->salary = salary;
    } else {
        printf("Record not found\n");
    }
}

// Function to delete a record from the database
void delete_record(record_t *db, int size, char *name) {
    int i = 0;
    for (i = 0; i < size; i++) {
        if (strcmp(db[i].name, name) == 0) {
            break;
        }
    }
    if (i == size) {
        printf("Record not found\n");
        return;
    }
    memset(&db[i], 0, sizeof(record_t));
}

int main() {
    record_t db[DB_SIZE];
    int size = 0;

    // Insert some records
    insert_record(db, DB_SIZE, "John", 25, 50000.0);
    insert_record(db, DB_SIZE, "Jane", 30, 60000.0);
    insert_record(db, DB_SIZE, "Bob", 35, 70000.0);

    // Search for a record
    record_t *found = search_record(db, DB_SIZE, "John");
    if (found != NULL) {
        printf("Found record: %s, %d, %f\n", found->name, found->age, found->salary);
    } else {
        printf("Record not found\n");
    }

    // Update a record
    update_record(db, DB_SIZE, "John", 30, 80000.0);

    // Delete a record
    delete_record(db, DB_SIZE, "Jane");

    return 0;
}