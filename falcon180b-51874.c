//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_NAME_LEN 100
#define MAX_VALUE_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char value[MAX_VALUE_LEN];
} Record;

typedef struct {
    int num_rows;
    int num_cols;
    Record data[MAX_ROWS][MAX_COLS];
} Table;

void init_table(Table *table) {
    table->num_rows = 0;
    table->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            table->data[i][j].name[0] = '\0';
            table->data[i][j].value[0] = '\0';
        }
    }
}

void add_record(Table *table, int row, int col, const char *name, const char *value) {
    if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS) {
        strncpy(table->data[row][col].name, name, MAX_NAME_LEN - 1);
        strncpy(table->data[row][col].value, value, MAX_VALUE_LEN - 1);
        table->num_rows = row + 1;
        table->num_cols = col + 1;
    }
}

void print_table(const Table *table) {
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            printf("%s = %s\n", table->data[i][j].name, table->data[i][j].value);
        }
    }
}

int main() {
    Table table;
    init_table(&table);

    add_record(&table, 0, 0, "Name", "Alice");
    add_record(&table, 0, 1, "Age", "30");
    add_record(&table, 1, 0, "Name", "Bob");
    add_record(&table, 1, 1, "Age", "25");

    print_table(&table);

    return 0;
}