//Falcon-180B DATASET v1.0 Category: Database querying ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_VALUE_LEN 1000
#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Cell;

typedef struct {
    int num_rows;
    int num_cols;
    Cell cells[MAX_ROWS][MAX_COLS];
} Table;

void initialize_table(Table *table) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            table->cells[i][j].name[0] = '\0';
            table->cells[i][j].value[0] = '\0';
        }
    }
    table->num_rows = 0;
    table->num_cols = 0;
}

void add_cell(Table *table, int row, int col, const char *name, const char *value) {
    if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS) {
        strncpy(table->cells[row][col].name, name, MAX_NAME_LEN);
        strncpy(table->cells[row][col].value, value, MAX_VALUE_LEN);
        table->num_rows = row + 1;
        table->num_cols = col + 1;
    }
}

void print_table(Table *table) {
    int i, j;
    for (i = 0; i < table->num_rows; i++) {
        for (j = 0; j < table->num_cols; j++) {
            printf("%-20s %s\n", table->cells[i][j].name, table->cells[i][j].value);
        }
    }
}

int main() {
    Table table;
    initialize_table(&table);

    add_cell(&table, 0, 0, "ID", "1");
    add_cell(&table, 0, 1, "Name", "John");
    add_cell(&table, 1, 0, "ID", "2");
    add_cell(&table, 1, 1, "Name", "Jane");

    print_table(&table);

    return 0;
}