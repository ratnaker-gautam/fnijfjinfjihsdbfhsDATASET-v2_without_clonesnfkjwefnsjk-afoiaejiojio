//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_NUM_ROWS 100
#define MAX_NUM_COLS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int num_rows;
    int num_cols;
    int **data;
} Table;

void create_table(Table *table, char *name, int num_rows, int num_cols) {
    strcpy(table->name, name);
    table->num_rows = num_rows;
    table->num_cols = num_cols;
    table->data = malloc(num_rows * sizeof(int *));
    for (int i = 0; i < num_rows; i++) {
        table->data[i] = malloc(num_cols * sizeof(int));
    }
}

void insert_row(Table *table, int row_num, int *data) {
    for (int i = 0; i < table->num_cols; i++) {
        table->data[row_num][i] = data[i];
    }
}

void delete_row(Table *table, int row_num) {
    for (int i = row_num; i < table->num_rows - 1; i++) {
        memcpy(table->data[i], table->data[i + 1], table->num_cols * sizeof(int));
    }
    table->num_rows--;
    table->data = realloc(table->data, table->num_rows * sizeof(int *));
}

void print_table(Table *table) {
    printf("Table: %s\n", table->name);
    printf("Rows: %d\n", table->num_rows);
    printf("Cols: %d\n", table->num_cols);
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            printf("%d ", table->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Table table;
    create_table(&table, "MyTable", 5, 3);
    insert_row(&table, 0, (int []) {1, 2, 3});
    insert_row(&table, 1, (int []) {4, 5, 6});
    insert_row(&table, 2, (int []) {7, 8, 9});
    print_table(&table);
    delete_row(&table, 1);
    print_table(&table);
    return 0;
}