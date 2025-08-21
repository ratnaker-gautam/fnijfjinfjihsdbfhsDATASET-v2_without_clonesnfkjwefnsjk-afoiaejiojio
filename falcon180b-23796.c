//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char address[MAX_NAME_LEN];
} Person;

typedef struct {
    int num_rows;
    int num_cols;
    Person data[MAX_ROWS][MAX_COLS];
} Database;

void init_database(Database* db) {
    db->num_rows = 0;
    db->num_cols = 0;
    memset(db->data, 0, sizeof(Person) * MAX_ROWS * MAX_COLS);
}

void add_person(Database* db, const char* name, int age, const char* address) {
    Person* row = &db->data[db->num_rows][0];
    int col = 0;

    strncpy(row->name, name, MAX_NAME_LEN);
    row->age = age;
    strncpy(row->address, address, MAX_NAME_LEN);

    if (++db->num_cols >= MAX_COLS) {
        db->num_cols = 0;
        ++db->num_rows;
    }
}

void print_database(const Database* db) {
    int i, j;

    for (i = 0; i < db->num_rows; ++i) {
        for (j = 0; j < db->num_cols; ++j) {
            printf("%s %d %s\n", db->data[i][j].name, db->data[i][j].age, db->data[i][j].address);
        }
    }
}

int main() {
    Database db;
    init_database(&db);

    add_person(&db, "Alice", 25, "123 Main St.");
    add_person(&db, "Bob", 30, "456 Elm St.");
    add_person(&db, "Charlie", 35, "789 Oak St.");

    print_database(&db);

    return 0;
}