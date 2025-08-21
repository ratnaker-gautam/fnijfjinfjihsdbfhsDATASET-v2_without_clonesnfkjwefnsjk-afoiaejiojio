//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA 1000

typedef struct {
    int num_rows;
    int num_cols;
    char data[MAX_DATA];
} Table;

Table *create_table() {
    Table *table = malloc(sizeof(Table));
    if (table == NULL) {
        printf("Error: Failed to allocate memory for table.\n");
        exit(1);
    }
    table->num_rows = 0;
    table->num_cols = 0;
    strcpy(table->data, "");
    return table;
}

void add_row(Table *table, char *row_data) {
    if (table->num_rows >= MAX_ROWS) {
        printf("Error: Table is full. Cannot add more rows.\n");
        return;
    }
    strcat(table->data, row_data);
    strcat(table->data, "\n");
    table->num_rows++;
}

void add_col(Table *table, char *col_data) {
    if (table->num_cols >= MAX_COLS) {
        printf("Error: Table is full. Cannot add more columns.\n");
        return;
    }
    strcat(table->data, col_data);
    strcat(table->data, ",");
    table->num_cols++;
}

void print_table(Table *table) {
    printf("Table:\n");
    printf("%s", table->data);
}

int main() {
    Table *table = create_table();
    add_row(table, "Name,Age,Gender");
    add_row(table, "John,25,Male");
    add_row(table, "Jane,30,Female");
    add_col(table, "Occupation");
    add_row(table, "Doctor");
    add_row(table, "Engineer");
    print_table(table);
    free(table);
    return 0;
}