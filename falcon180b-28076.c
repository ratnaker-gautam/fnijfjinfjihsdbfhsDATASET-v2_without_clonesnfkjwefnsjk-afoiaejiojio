//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_SIZE 1000

typedef struct {
    char *data;
    int size;
} Data;

typedef struct {
    char *name;
    Data **data;
    int num_rows;
    int num_cols;
} Table;

Table *create_table(char *name) {
    Table *table = (Table *)malloc(sizeof(Table));
    table->name = name;
    table->data = (Data **)malloc(MAX_ROWS * sizeof(Data *));
    table->num_rows = 0;
    table->num_cols = 0;
    return table;
}

void add_row(Table *table, char *data, int size) {
    Data *row = (Data *)malloc(sizeof(Data));
    row->data = (char *)malloc(size + 1);
    strcpy(row->data, data);
    row->size = size;
    table->data[table->num_rows++] = row;
    if (table->num_cols == 0) {
        table->num_cols = size;
    } else if (size!= table->num_cols) {
        printf("Error: Rows must have the same number of columns.\n");
        exit(1);
    }
}

void print_table(Table *table) {
    int i, j;
    for (i = 0; i < table->num_rows; i++) {
        for (j = 0; j < table->num_cols; j++) {
            printf("%s ", table->data[i]->data);
        }
        printf("\n");
    }
}

int main() {
    Table *table = create_table("example");
    add_row(table, "Name", 4);
    add_row(table, "Age", 3);
    add_row(table, "Gender", 6);
    add_row(table, "John", 4);
    add_row(table, "25", 2);
    add_row(table, "Male", 4);
    add_row(table, "Jane", 4);
    add_row(table, "30", 2);
    add_row(table, "Female", 7);
    print_table(table);
    return 0;
}