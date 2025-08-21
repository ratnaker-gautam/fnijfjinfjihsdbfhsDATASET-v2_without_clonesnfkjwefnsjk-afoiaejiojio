//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char address[MAX_NAME_LEN];
} Person;

typedef struct {
    Person data[MAX_ROWS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database* db) {
    db->num_rows = 0;
    db->num_cols = 3;
}

int add_person(Database* db, const char* name, int age, const char* address) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Database is full.\n");
        return -1;
    }

    Person* new_person = &db->data[db->num_rows];
    strncpy(new_person->name, name, MAX_NAME_LEN);
    new_person->age = age;
    strncpy(new_person->address, address, MAX_NAME_LEN);

    db->num_rows++;
    return 0;
}

int search_person_by_name(Database* db, const char* name) {
    for (int i = 0; i < db->num_rows; i++) {
        if (strcmp(db->data[i].name, name) == 0) {
            printf("Name: %s\nAge: %d\nAddress: %s\n", db->data[i].name, db->data[i].age, db->data[i].address);
            return 0;
        }
    }

    printf("Person not found.\n");
    return -1;
}

int main() {
    Database db;
    init_database(&db);

    add_person(&db, "John Doe", 30, "123 Main St.");
    add_person(&db, "Jane Smith", 25, "456 Elm St.");

    search_person_by_name(&db, "John Doe");
    search_person_by_name(&db, "Jane Smith");
    search_person_by_name(&db, "Bob Johnson");

    return 0;
}