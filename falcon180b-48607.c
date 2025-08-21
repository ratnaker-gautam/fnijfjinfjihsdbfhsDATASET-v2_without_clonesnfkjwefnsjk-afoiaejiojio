//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

// Define a structure for each row in the database
typedef struct {
    char *data[MAX_COLS];
} Row;

// Define a structure for the database
typedef struct {
    Row rows[MAX_ROWS];
    int num_rows;
    int num_cols;
} Database;

// Function to initialize the database
void init_database(Database *db) {
    db->num_rows = 0;
    db->num_cols = 0;
}

// Function to add a row to the database
void add_row(Database *db, char *row_data[], int num_cols) {
    if (db->num_rows >= MAX_ROWS) {
        printf("Error: Maximum number of rows exceeded.\n");
        return;
    }
    if (db->num_cols == 0) {
        db->num_cols = num_cols;
    } else if (num_cols!= db->num_cols) {
        printf("Error: Inconsistent number of columns.\n");
        return;
    }
    int i;
    for (i = 0; i < num_cols; i++) {
        db->rows[db->num_rows].data[i] = strdup(row_data[i]);
    }
    db->num_rows++;
}

// Function to retrieve a row from the database
Row* get_row(Database *db, int row_num) {
    if (row_num < 0 || row_num >= db->num_rows) {
        return NULL;
    }
    return &db->rows[row_num];
}

// Function to retrieve a cell from the database
char* get_cell(Database *db, int row_num, int col_num) {
    Row *row = get_row(db, row_num);
    if (row == NULL) {
        return NULL;
    }
    return row->data[col_num];
}

// Function to print the database
void print_database(Database *db) {
    int i, j;
    for (i = 0; i < db->num_rows; i++) {
        for (j = 0; j < db->num_cols; j++) {
            printf("%s ", db->rows[i].data[j]);
        }
        printf("\n");
    }
}

int main() {
    Database db;
    init_database(&db);
    char *row_data[] = {"John", "Doe", "25"};
    add_row(&db, row_data, 3);
    char *row_data2[] = {"Jane", "Doe", "30"};
    add_row(&db, row_data2, 3);
    print_database(&db);
    char *cell_data = get_cell(&db, 1, 1);
    printf("Cell data: %s\n", cell_data);
    return 0;
}