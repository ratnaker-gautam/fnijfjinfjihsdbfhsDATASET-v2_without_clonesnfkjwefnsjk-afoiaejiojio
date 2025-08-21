//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 100
#define MAX_COLS 100

// Structure for a cell in the database
typedef struct {
    char value[100];
} Cell;

// Structure for a row in the database
typedef struct {
    int num_cols;
    Cell cells[MAX_COLS];
} Row;

// Structure for the database
typedef struct {
    int num_rows;
    Row rows[MAX_ROWS];
} Database;

// Function to initialize the database
void init_database(Database *db) {
    db->num_rows = 0;
}

// Function to add a row to the database
void add_row(Database *db, int num_cols) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Maximum number of rows reached.\n");
        exit(1);
    }

    Row *row = &db->rows[db->num_rows];
    row->num_cols = num_cols;

    for (int i = 0; i < num_cols; i++) {
        row->cells[i].value[0] = '\0';
    }

    db->num_rows++;
}

// Function to add a cell to a row
void add_cell(Row *row, int col_index, char *value) {
    if (col_index >= row->num_cols || col_index < 0) {
        printf("Error: Column index out of range.\n");
        exit(1);
    }

    Cell *cell = &row->cells[col_index];
    strcpy(cell->value, value);
}

// Function to print the database
void print_database(Database *db) {
    for (int i = 0; i < db->num_rows; i++) {
        printf("Row %d:\n", i + 1);

        for (int j = 0; j < db->rows[i].num_cols; j++) {
            printf("Column %d: %s\n", j + 1, db->rows[i].cells[j].value);
        }

        printf("\n");
    }
}

// Function to search for a value in the database
int search_database(Database *db, char *value) {
    for (int i = 0; i < db->num_rows; i++) {
        for (int j = 0; j < db->rows[i].num_cols; j++) {
            if (strcmp(db->rows[i].cells[j].value, value) == 0) {
                return 1;
            }
        }
    }

    return 0;
}

int main() {
    Database db;
    init_database(&db);

    add_row(&db, 3);
    add_cell(&db.rows[0], 0, "Name");
    add_cell(&db.rows[0], 1, "Age");
    add_cell(&db.rows[0], 2, "Gender");

    add_row(&db, 3);
    add_cell(&db.rows[1], 0, "John");
    add_cell(&db.rows[1], 1, "25");
    add_cell(&db.rows[1], 2, "Male");

    add_row(&db, 3);
    add_cell(&db.rows[2], 0, "Jane");
    add_cell(&db.rows[2], 1, "30");
    add_cell(&db.rows[2], 2, "Female");

    print_database(&db);

    if (search_database(&db, "John")) {
        printf("Value found in the database.\n");
    } else {
        printf("Value not found in the database.\n");
    }

    return 0;
}