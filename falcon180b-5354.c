//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 50
#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    int age;
    char address[MAX_LEN];
} Person;

typedef struct {
    Person data[MAX_ROWS][MAX_COLS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
}

void add_row(Database *db) {
    db->num_rows++;
}

void add_col(Database *db) {
    db->num_cols++;
}

void set_data(Database *db, int row, int col, Person *person) {
    db->data[row][col] = *person;
}

Person get_data(Database *db, int row, int col) {
    return db->data[row][col];
}

void print_data(Database *db, int row, int col) {
    Person person = get_data(db, row, col);
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Address: %s\n", person.address);
}

int main() {
    Database db;
    init_database(&db);

    add_row(&db);
    add_col(&db);

    Person p1, p2, p3;

    strcpy(p1.name, "John");
    p1.age = 25;
    strcpy(p1.address, "123 Main St");

    strcpy(p2.name, "Jane");
    p2.age = 30;
    strcpy(p2.address, "456 Maple Ave");

    strcpy(p3.name, "Bob");
    p3.age = 40;
    strcpy(p3.address, "789 Oak St");

    set_data(&db, 0, 0, &p1);
    set_data(&db, 0, 1, &p2);
    set_data(&db, 0, 2, &p3);

    print_data(&db, 0, 0);
    print_data(&db, 0, 1);
    print_data(&db, 0, 2);

    return 0;
}