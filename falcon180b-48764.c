//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_NUM_COLUMNS 10
#define MAX_NUM_ROWS 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int num_columns;
    int num_rows;
    int **data;
} Table;

void create_table(Table *table, char *name, int num_columns, int num_rows) {
    strcpy(table->name, name);
    table->num_columns = num_columns;
    table->num_rows = num_rows;
    table->data = (int **)malloc(num_columns * sizeof(int *));
    for (int i = 0; i < num_columns; i++) {
        table->data[i] = (int *)malloc(num_rows * sizeof(int));
    }
}

void destroy_table(Table *table) {
    for (int i = 0; i < table->num_columns; i++) {
        free(table->data[i]);
    }
    free(table->data);
}

void print_table(Table *table) {
    printf("Table name: %s\n", table->name);
    printf("Number of columns: %d\n", table->num_columns);
    printf("Number of rows: %d\n", table->num_rows);
    for (int i = 0; i < table->num_columns; i++) {
        for (int j = 0; j < table->num_rows; j++) {
            printf("%d ", table->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Table table;
    create_table(&table, "example_table", 3, 5);
    table.data[0][0] = 1;
    table.data[0][1] = 2;
    table.data[0][2] = 3;
    table.data[0][3] = 4;
    table.data[0][4] = 5;
    table.data[1][0] = 6;
    table.data[1][1] = 7;
    table.data[1][2] = 8;
    table.data[1][3] = 9;
    table.data[1][4] = 10;
    table.data[2][0] = 11;
    table.data[2][1] = 12;
    table.data[2][2] = 13;
    table.data[2][3] = 14;
    table.data[2][4] = 15;
    print_table(&table);
    destroy_table(&table);
    return 0;
}