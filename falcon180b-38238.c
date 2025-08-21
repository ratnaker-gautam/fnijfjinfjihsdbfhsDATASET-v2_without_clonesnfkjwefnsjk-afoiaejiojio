//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_AGE 150
#define MAX_ROWS 100
#define MAX_COLS 3

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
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

int add_person(Database* db, const char* name, int age) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: maximum number of rows reached.\n");
        return -1;
    }

    Person* new_person = &db->data[db->num_rows];
    strncpy(new_person->name, name, MAX_NAME_LEN);
    new_person->age = age;
    db->num_rows++;

    return 0;
}

int query_by_name(const Database* db, const char* name) {
    for (int i = 0; i < db->num_rows; i++) {
        if (strcmp(db->data[i].name, name) == 0) {
            printf("Name: %s\n", db->data[i].name);
            printf("Age: %d\n", db->data[i].age);
            return 0;
        }
    }

    printf("No results found.\n");
    return -1;
}

int query_by_age(const Database* db, int age) {
    for (int i = 0; i < db->num_rows; i++) {
        if (db->data[i].age == age) {
            printf("Name: %s\n", db->data[i].name);
            printf("Age: %d\n", db->data[i].age);
            return 0;
        }
    }

    printf("No results found.\n");
    return -1;
}

int main() {
    Database db;
    init_database(&db);

    add_person(&db, "Alice", 25);
    add_person(&db, "Bob", 30);
    add_person(&db, "Charlie", 35);

    query_by_name(&db, "Alice");
    query_by_age(&db, 30);

    return 0;
}