//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_ROWS 100
#define MAX_COLS 10

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char gender;
} Person;

typedef struct {
    Person data[MAX_ROWS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database* db) {
    db->num_rows = 0;
    db->num_cols = 0;
}

int add_person(Database* db, const char* name, int age, char gender) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Maximum number of rows reached.\n");
        return -1;
    }

    Person* person = &db->data[db->num_rows];
    strncpy(person->name, name, MAX_NAME_LEN);
    person->age = age;
    person->gender = gender;

    db->num_rows++;
    return 0;
}

int search_person_by_name(const Database* db, const char* name) {
    for (int i = 0; i < db->num_rows; i++) {
        if (strcmp(db->data[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Database db;
    init_database(&db);

    // Add Romeo and Juliet
    add_person(&db, "Romeo", 25, 'M');
    add_person(&db, "Juliet", 23, 'F');

    // Search for Romeo and Juliet
    int romeo_idx = search_person_by_name(&db, "Romeo");
    int juliet_idx = search_person_by_name(&db, "Juliet");

    if (romeo_idx!= -1 && juliet_idx!= -1) {
        printf("Romeo and Juliet found in the database!\n");
    } else {
        printf("One or both of Romeo and Juliet not found in the database.\n");
    }

    return 0;
}