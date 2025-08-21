//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: single-threaded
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
} Person;

typedef struct {
    int num_rows;
    int num_cols;
    Person data[MAX_ROWS][MAX_COLS];
} Database;

void create_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
    memset(db->data, 0, sizeof(Person) * MAX_ROWS * MAX_COLS);
}

void add_row(Database *db) {
    db->num_rows++;
    db->num_cols = 0;
    memset(db->data[db->num_rows - 1], 0, sizeof(Person) * MAX_COLS);
}

void add_col(Database *db, char *name, int age, float salary) {
    db->num_cols++;
    strcpy(db->data[db->num_rows - 1][db->num_cols - 1].name, name);
    db->data[db->num_rows - 1][db->num_cols - 1].age = age;
    db->data[db->num_rows - 1][db->num_cols - 1].salary = salary;
}

void print_database(Database *db) {
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->num_cols; j++) {
            printf("Name: %s Age: %d Salary: %.2f\n", db->data[i][j].name, db->data[i][j].age, db->data[i][j].salary);
        }
        printf("\n");
    }
}

int main() {
    Database db;
    create_database(&db);
    add_row(&db);
    add_col(&db, "John Doe", 25, 50000.00);
    add_col(&db, "Jane Smith", 30, 60000.00);
    print_database(&db);
    return 0;
}