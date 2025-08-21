//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_NAME_LEN 50
#define MAX_VALUE_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Cell;

typedef struct {
    int num_rows;
    int num_cols;
    Cell cells[MAX_ROWS][MAX_COLS];
} Table;

void init_table(Table *table) {
    table->num_rows = 0;
    table->num_cols = 0;
}

void add_row(Table *table) {
    table->num_rows++;
}

void add_col(Table *table) {
    table->num_cols++;
}

void set_cell(Table *table, int row, int col, char *name, char *value) {
    strncpy(table->cells[row][col].name, name, MAX_NAME_LEN);
    strncpy(table->cells[row][col].value, value, MAX_VALUE_LEN);
}

void print_table(Table *table) {
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            printf("%s | %s\n", table->cells[i][j].name, table->cells[i][j].value);
        }
        printf("\n");
    }
}

int main() {
    Table table;
    init_table(&table);

    add_row(&table);
    add_col(&table);

    set_cell(&table, 0, 0, "Name", "John Doe");
    set_cell(&table, 0, 1, "Age", "30");

    print_table(&table);

    return 0;
}