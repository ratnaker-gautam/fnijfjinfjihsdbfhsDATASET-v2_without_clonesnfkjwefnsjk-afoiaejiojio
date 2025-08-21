//Falcon-180B DATASET v1.0 Category: Database querying ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of columns and rows in the database
#define MAX_COLUMNS 10
#define MAX_ROWS 100

// Define the structure of a database row
typedef struct {
    char *values[MAX_COLUMNS]; // Array of column values
} Row;

// Define the structure of a database table
typedef struct {
    int num_rows; // Number of rows in the table
    int num_columns; // Number of columns in the table
    Row *rows; // Array of rows
} Table;

// Function to create a new empty table
Table *create_table(int num_columns) {
    Table *table = (Table*) malloc(sizeof(Table));
    table->num_rows = 0;
    table->num_columns = num_columns;
    table->rows = (Row*) malloc(sizeof(Row) * MAX_ROWS);
    return table;
}

// Function to add a row to the table
void add_row(Table *table, char *values[]) {
    Row *row = (Row*) malloc(sizeof(Row));
    int i;
    for (i = 0; i < table->num_columns; i++) {
        row->values[i] = strdup(values[i]);
    }
    table->rows[table->num_rows++] = *row;
    free(row);
}

// Function to print the table
void print_table(Table *table) {
    int i, j;
    for (i = 0; i < table->num_rows; i++) {
        for (j = 0; j < table->num_columns; j++) {
            printf("%s ", table->rows[i].values[j]);
        }
        printf("\n");
    }
}

// Function to query the table based on a column value
void query_table(Table *table, int column_index, char *value) {
    int i;
    for (i = 0; i < table->num_rows; i++) {
        if (strcmp(table->rows[i].values[column_index], value) == 0) {
            printf("Row %d:\n", i+1);
            print_table_row(table->rows[i]);
        }
    }
}

// Function to print a single row of the table
void print_table_row(Row row) {
    int i;
    for (i = 0; i < MAX_COLUMNS; i++) {
        printf("%s ", row.values[i]);
    }
    printf("\n");
}

// Main function
int main() {
    Table *table = create_table(3); // Create a table with 3 columns
    add_row(table, (char*[]) {"John", "Doe", "25"}); // Add a row to the table
    add_row(table, (char*[]) {"Jane", "Doe", "30"}); // Add another row to the table
    query_table(table, 0, "John"); // Query the table based on the first column
    query_table(table, 2, "30"); // Query the table based on the third column
    return 0;
}