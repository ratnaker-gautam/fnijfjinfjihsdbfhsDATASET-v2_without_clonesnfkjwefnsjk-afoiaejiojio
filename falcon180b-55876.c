//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROWS 1000
#define MAX_COLUMNS 1000
#define MAX_DATA_SIZE 65535

typedef struct {
    char **data;
    int num_rows;
    int num_columns;
} Table;

void init_table(Table *table) {
    table->data = NULL;
    table->num_rows = 0;
    table->num_columns = 0;
}

void free_table(Table *table) {
    int i;
    for (i = 0; i < table->num_rows; i++) {
        free(table->data[i]);
    }
    free(table->data);
    table->data = NULL;
    table->num_rows = 0;
    table->num_columns = 0;
}

void set_cell(Table *table, int row, int col, char *data) {
    if (row >= 0 && row < table->num_rows && col >= 0 && col < table->num_columns) {
        table->data[row][col] = strdup(data);
    } else {
        printf("Error: Invalid cell coordinates\n");
    }
}

char *get_cell(Table *table, int row, int col) {
    if (row >= 0 && row < table->num_rows && col >= 0 && col < table->num_columns) {
        return table->data[row][col];
    } else {
        return NULL;
    }
}

void print_table(Table *table) {
    int i, j;
    for (i = 0; i < table->num_rows; i++) {
        for (j = 0; j < table->num_columns; j++) {
            printf("%s\t", get_cell(table, i, j));
        }
        printf("\n");
    }
}

int main() {
    Table table;
    init_table(&table);

    set_cell(&table, 0, 0, "Name");
    set_cell(&table, 0, 1, "Age");
    set_cell(&table, 0, 2, "Gender");

    set_cell(&table, 1, 0, "John");
    set_cell(&table, 1, 1, "25");
    set_cell(&table, 1, 2, "Male");

    set_cell(&table, 2, 0, "Jane");
    set_cell(&table, 2, 1, "30");
    set_cell(&table, 2, 2, "Female");

    print_table(&table);

    free_table(&table);

    return 0;
}