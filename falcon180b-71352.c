//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    int age;
} Person;

typedef struct {
    Person data[MAX_ROWS][MAX_COLS];
    int num_rows;
    int num_cols;
} Database;

void init_database(Database* db) {
    db->num_rows = 0;
    db->num_cols = 0;
}

int add_data(Database* db, Person* data) {
    if (db->num_rows >= MAX_ROWS || db->num_cols >= MAX_COLS) {
        return -1;
    }

    int row = db->num_rows;
    int col = db->num_cols;

    db->data[row][col] = *data;
    db->num_rows++;
    db->num_cols++;

    return 0;
}

int query_data(Database* db, int row, int col, Person* result) {
    if (row >= db->num_rows || col >= db->num_cols) {
        return -1;
    }

    *result = db->data[row][col];

    return 0;
}

int main() {
    Database db;
    init_database(&db);

    Person p1 = {"John", 25};
    Person p2 = {"Jane", 30};
    Person p3 = {"Bob", 20};

    add_data(&db, &p1);
    add_data(&db, &p2);
    add_data(&db, &p3);

    Person result;
    query_data(&db, 0, 0, &result);
    printf("Name: %s, Age: %d\n", result.name, result.age);

    query_data(&db, 1, 0, &result);
    printf("Name: %s, Age: %d\n", result.name, result.age);

    query_data(&db, 2, 0, &result);
    printf("Name: %s, Age: %d\n", result.name, result.age);

    return 0;
}