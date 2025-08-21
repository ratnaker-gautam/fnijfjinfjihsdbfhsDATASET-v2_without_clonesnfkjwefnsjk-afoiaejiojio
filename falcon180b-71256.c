//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_VALUE_LEN 100

typedef struct {
    char **values;
    int num_cols;
    char **col_names;
} Row;

typedef struct {
    Row **rows;
    int num_rows;
    char **table_name;
} Table;

Table *create_table(char *table_name) {
    Table *table = (Table *) malloc(sizeof(Table));

    table->table_name = strdup(table_name);
    table->num_rows = 0;
    table->rows = NULL;

    return table;
}

void add_row(Table *table, Row *row) {
    table->rows = (Row **) realloc(table->rows, sizeof(Row *) * (table->num_rows + 1));
    table->rows[table->num_rows++] = row;
}

Row *create_row(int num_cols) {
    Row *row = (Row *) malloc(sizeof(Row));

    row->values = (char **) malloc(sizeof(char *) * num_cols);
    row->num_cols = num_cols;
    row->col_names = NULL;

    for (int i = 0; i < num_cols; i++) {
        row->values[i] = NULL;
    }

    return row;
}

void set_value(Row *row, int col_idx, char *value) {
    row->values[col_idx] = strdup(value);
}

void set_col_name(Row *row, int col_idx, char *col_name) {
    row->col_names = (char **) realloc(row->col_names, sizeof(char *) * row->num_cols);
    row->col_names[col_idx] = strdup(col_name);
}

void print_table(Table *table) {
    printf("Table: %s\n", table->table_name);
    printf("Columns: ");

    for (int i = 0; i < table->rows[0]->num_cols; i++) {
        printf("%s ", table->rows[0]->col_names[i]);
    }

    printf("\n");

    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->rows[i]->num_cols; j++) {
            printf("%s ", table->rows[i]->values[j]);
        }
        printf("\n");
    }
}

int main() {
    Table *table = create_table("example");

    Row *row1 = create_row(3);
    set_col_name(row1, 0, "ID");
    set_col_name(row1, 1, "Name");
    set_col_name(row1, 2, "Age");

    set_value(row1, 0, "1");
    set_value(row1, 1, "John");
    set_value(row1, 2, "30");

    add_row(table, row1);

    Row *row2 = create_row(3);
    set_col_name(row2, 0, "ID");
    set_col_name(row2, 1, "Name");
    set_col_name(row2, 2, "Age");

    set_value(row2, 0, "2");
    set_value(row2, 1, "Jane");
    set_value(row2, 2, "25");

    add_row(table, row2);

    print_table(table);

    return 0;
}