//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 100
#define MAX_VALUE_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Cell;

typedef struct {
    int num_rows;
    int num_cols;
    Cell data[MAX_ROWS][MAX_COLS];
} Table;

void init_table(Table *table) {
    table->num_rows = 0;
    table->num_cols = 0;
    memset(table->data, 0, sizeof(table->data));
}

void add_row(Table *table) {
    table->num_rows++;
}

void add_col(Table *table) {
    table->num_cols++;
}

void set_cell(Table *table, int row, int col, const char *name, const char *value) {
    Cell *cell = &table->data[row][col];
    strncpy(cell->name, name, MAX_NAME_LEN - 1);
    strncpy(cell->value, value, MAX_VALUE_LEN - 1);
}

void print_table(const Table *table) {
    printf("+----+");
    for (int i = 0; i < table->num_cols; i++) {
        printf("-%*s+", MAX_NAME_LEN, "");
    }
    printf("\n");

    for (int i = 0; i < table->num_rows; i++) {
        printf("| ");
        for (int j = 0; j < table->num_cols; j++) {
            Cell *cell = &table->data[i][j];
            printf("%-*s | ", MAX_NAME_LEN, cell->name);
        }
        printf("\n");

        printf("+----+");
        for (int j = 0; j < table->num_cols; j++) {
            printf("-%*s+", MAX_NAME_LEN, "");
        }
        printf("\n");
    }
}

int main() {
    Table table;
    init_table(&table);

    add_row(&table);
    add_col(&table);
    set_cell(&table, 0, 0, "ID", "1");
    set_cell(&table, 0, 1, "Name", "John");

    add_row(&table);
    set_cell(&table, 1, 0, "ID", "2");
    set_cell(&table, 1, 1, "Name", "Jane");

    print_table(&table);

    return 0;
}