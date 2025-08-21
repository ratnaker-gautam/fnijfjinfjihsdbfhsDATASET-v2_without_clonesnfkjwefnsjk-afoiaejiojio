//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_SIZE 1000

typedef struct {
    char name[MAX_DATA_SIZE];
    int age;
    float salary;
} row_data;

typedef struct {
    row_data data[MAX_ROWS];
    int num_rows;
    int num_cols;
} database;

void create_database(database *db) {
    db->num_rows = 0;
    db->num_cols = 3;
    strcpy(db->data[0].name, "John Doe");
    db->data[0].age = 30;
    db->data[0].salary = 50000.50;

    strcpy(db->data[1].name, "Jane Smith");
    db->data[1].age = 28;
    db->data[1].salary = 45000.75;

    db->num_rows++;
}

void print_database(database *db) {
    int i, j;

    for (i = 0; i < db->num_rows; i++) {
        printf("Name: %s\n", db->data[i].name);
        printf("Age: %d\n", db->data[i].age);
        printf("Salary: $%.2f\n\n", db->data[i].salary);
    }
}

int main() {
    database db;

    create_database(&db);
    print_database(&db);

    return 0;
}