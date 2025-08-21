//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rows and columns in the database
#define MAX_ROWS 100
#define MAX_COLS 10

// Define the data types for the database
typedef enum {
    INT,
    FLOAT,
    STRING
} data_type;

// Define the structure for a database row
typedef struct {
    data_type type;
    union {
        int i;
        float f;
        char *s;
    } value;
} row;

// Define the structure for a database table
typedef struct {
    char *name;
    int num_rows;
    int num_cols;
    row **rows;
} table;

// Create a new database table
table *create_table(char *name, int num_rows, int num_cols) {
    table *t = malloc(sizeof(table));
    t->name = malloc(strlen(name) + 1);
    strcpy(t->name, name);
    t->num_rows = num_rows;
    t->num_cols = num_cols;
    t->rows = malloc(sizeof(row *) * num_rows);
    for (int i = 0; i < num_rows; i++) {
        t->rows[i] = malloc(sizeof(row) * num_cols);
    }
    return t;
}

// Free the memory allocated for a database table
void free_table(table *t) {
    for (int i = 0; i < t->num_rows; i++) {
        free(t->rows[i]);
    }
    free(t->rows);
    free(t->name);
    free(t);
}

// Insert a row into a database table
void insert_row(table *t, int row_num, row *row) {
    memcpy(t->rows[row_num], row, sizeof(row) * t->num_cols);
}

// Get a row from a database table
row *get_row(table *t, int row_num) {
    return t->rows[row_num];
}

// Print a database table
void print_table(table *t) {
    printf("%s:\n", t->name);
    for (int i = 0; i < t->num_rows; i++) {
        for (int j = 0; j < t->num_cols; j++) {
            switch (t->rows[i][j].type) {
                case INT:
                    printf("%d ", t->rows[i][j].value.i);
                    break;
                case FLOAT:
                    printf("%f ", t->rows[i][j].value.f);
                    break;
                case STRING:
                    printf("%s ", t->rows[i][j].value.s);
                    break;
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Create a database table
    table *t = create_table("students", 3, 4);

    // Insert rows into the database table
    row row1 = {INT, {1}};
    insert_row(t, 0, &row1);
    row row2 = {FLOAT, {3.14}};
    insert_row(t, 1, &row2);
    row row3 = {STRING, {"Alice"}};
    insert_row(t, 2, &row3);

    // Print the database table
    print_table(t);

    // Free the memory allocated for the database table
    free_table(t);

    return 0;
}