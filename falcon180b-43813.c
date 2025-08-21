//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

// Structure for a single cell in the database
typedef struct {
    char value[100]; // Maximum value length is 100 characters
} Cell;

// Structure for a single row in the database
typedef struct {
    int num_cols; // Number of columns in this row
    Cell cells[MAX_COLS]; // Array of cells
} Row;

// Structure for the entire database
typedef struct {
    int num_rows; // Number of rows in the database
    Row rows[MAX_ROWS]; // Array of rows
} Database;

// Function to create a new empty database
Database* create_database() {
    Database* db = malloc(sizeof(Database));
    if (db == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }
    db->num_rows = 0;
    return db;
}

// Function to add a new row to the database
void add_row(Database* db, int num_cols) {
    Row* row = malloc(sizeof(Row));
    if (row == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }
    row->num_cols = num_cols;
    db->rows[db->num_rows++] = *row;
    free(row);
}

// Function to add a new cell to the specified row and column
void add_cell(Database* db, int row_idx, int col_idx, char* value) {
    Row* row = &db->rows[row_idx];
    Cell* cell = &row->cells[col_idx];
    strcpy(cell->value, value);
}

// Function to print the entire database
void print_database(Database* db) {
    for (int i = 0; i < db->num_rows; i++) {
        printf("Row %d:\n", i);
        for (int j = 0; j < db->rows[i].num_cols; j++) {
            printf("  Column %d: %s\n", j, db->rows[i].cells[j].value);
        }
    }
}

// Example usage of the database functions
int main() {
    Database* db = create_database();
    add_row(db, 3); // Add a new row with 3 columns
    add_cell(db, 0, 0, "Name");
    add_cell(db, 0, 1, "Age");
    add_cell(db, 0, 2, "City");
    add_row(db, 3); // Add another row with 3 columns
    add_cell(db, 1, 0, "John");
    add_cell(db, 1, 1, "25");
    add_cell(db, 1, 2, "New York");
    print_database(db);
    return 0;
}