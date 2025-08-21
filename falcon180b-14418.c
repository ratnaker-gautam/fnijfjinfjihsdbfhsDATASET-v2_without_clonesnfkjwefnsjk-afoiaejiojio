//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50

// Struct for a database row
typedef struct {
    char *data[MAX_COLS];
} Row;

// Struct for a database table
typedef struct {
    char name[MAX_NAME_LEN];
    int num_rows;
    int num_cols;
    Row *rows;
} Table;

// Function to create a new empty table
Table* create_table(char *name) {
    Table *table = (Table*) malloc(sizeof(Table));
    strcpy(table->name, name);
    table->num_rows = 0;
    table->num_cols = 0;
    table->rows = NULL;
    return table;
}

// Function to add a row to a table
void add_row(Table *table, char *row_data[]) {
    Row *row = (Row*) malloc(sizeof(Row));
    int i;
    for (i = 0; i < table->num_cols; i++) {
        row->data[i] = row_data[i];
    }
    table->rows = (Row*) realloc(table->rows, sizeof(Row) * (table->num_rows + 1));
    table->rows[table->num_rows] = *row;
    table->num_rows++;
}

// Function to print a table
void print_table(Table *table) {
    int i, j;
    printf("Table: %s\n", table->name);
    printf("Columns:\n");
    for (i = 0; i < table->num_cols; i++) {
        printf("%s ", table->rows[0].data[i]);
    }
    printf("\n");
    for (i = 0; i < table->num_rows; i++) {
        for (j = 0; j < table->num_cols; j++) {
            printf("%s ", table->rows[i].data[j]);
        }
        printf("\n");
    }
}

// Function to delete a table and all its rows
void delete_table(Table *table) {
    int i;
    for (i = 0; i < table->num_rows; i++) {
        free(table->rows[i].data);
    }
    free(table->rows);
    free(table);
}

int main() {
    // Create a new table
    Table *table = create_table("My Table");

    // Add some rows
    add_row(table, ("Name", "Age", "Gender"));
    add_row(table, ("John", "25", "Male"));
    add_row(table, ("Jane", "30", "Female"));
    add_row(table, ("Bob", "40", "Male"));

    // Print the table
    print_table(table);

    // Delete the table
    delete_table(table);

    return 0;
}