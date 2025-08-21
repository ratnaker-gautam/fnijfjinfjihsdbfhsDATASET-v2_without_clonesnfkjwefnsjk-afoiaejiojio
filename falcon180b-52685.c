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
} Record;

typedef struct {
    Record data[MAX_ROWS][MAX_COLS];
    int rows;
    int cols;
} Database;

void init_database(Database *db) {
    db->rows = 0;
    db->cols = 0;
}

int add_row(Database *db) {
    if (db->rows >= MAX_ROWS) {
        printf("Error: Cannot add row. Max rows reached.\n");
        return -1;
    }
    db->rows++;
    return 0;
}

int add_col(Database *db) {
    if (db->cols >= MAX_COLS) {
        printf("Error: Cannot add column. Max columns reached.\n");
        return -1;
    }
    db->cols++;
    return 0;
}

int add_record(Database *db, char *name, int age, float salary) {
    int row = db->rows - 1;
    int col = db->cols - 1;
    strcpy(db->data[row][col].name, name);
    db->data[row][col].age = age;
    db->data[row][col].salary = salary;
    return 0;
}

int display_record(Database *db, int row, int col) {
    if (row >= db->rows || col >= db->cols) {
        printf("Error: Invalid row or column.\n");
        return -1;
    }
    printf("Name: %s\nAge: %d\nSalary: %.2f\n", db->data[row][col].name, db->data[row][col].age, db->data[row][col].salary);
    return 0;
}

int main() {
    Database db;
    init_database(&db);

    // Add rows and columns
    add_row(&db);
    add_row(&db);
    add_col(&db);
    add_col(&db);

    // Add records
    add_record(&db, "John Doe", 30, 50000.00);
    add_record(&db, "Jane Doe", 28, 45000.00);

    // Display records
    display_record(&db, 0, 0);
    display_record(&db, 0, 1);
    display_record(&db, 1, 0);

    return 0;
}