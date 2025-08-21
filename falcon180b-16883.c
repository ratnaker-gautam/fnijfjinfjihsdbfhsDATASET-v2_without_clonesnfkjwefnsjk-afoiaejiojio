//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_ROWS 1000
#define MAX_COLS 1000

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
    memset(db->data, 0, sizeof(db->data));
}

void add_person(Database* db, const char* name, int age, const char* address) {
    Person p = {
       .name = strdup(name),
       .age = age,
       .address = strdup(address)
    };

    if (db->num_rows >= MAX_ROWS || db->num_cols >= MAX_COLS) {
        printf("Error: database is full\n");
        return;
    }

    int row = db->num_rows;
    int col = db->num_cols++;

    db->data[row][col] = p;
}

void print_person(const Person* p) {
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Address: %s\n", p->address);
}

void print_database(const Database* db) {
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            print_person(&db->data[i][j]);
        }
    }
}

int main() {
    Database db;
    init_database(&db);

    add_person(&db, "John Doe", 30, "123 Main St.");
    add_person(&db, "Jane Smith", 25, "456 Elm St.");

    print_database(&db);

    return 0;
}