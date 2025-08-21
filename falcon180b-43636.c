//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUM_ROWS 100
#define MAX_NUM_COLUMNS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_rows;
    int num_columns;
    int **data;
} Table;

void create_table(Table *table, char *name, int num_rows, int num_columns) {
    strcpy(table->name, name);
    table->num_rows = num_rows;
    table->num_columns = num_columns;
    table->data = (int **)malloc(num_rows * sizeof(int *));
    for (int i = 0; i < num_rows; i++) {
        table->data[i] = (int *)malloc(num_columns * sizeof(int));
        for (int j = 0; j < num_columns; j++) {
            table->data[i][j] = 0;
        }
    }
}

void delete_table(Table *table) {
    for (int i = 0; i < table->num_rows; i++) {
        free(table->data[i]);
    }
    free(table->data);
}

void print_table(Table *table) {
    printf("Table Name: %s\n", table->name);
    printf("Number of Rows: %d\n", table->num_rows);
    printf("Number of Columns: %d\n", table->num_columns);
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_columns; j++) {
            printf("%d ", table->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Table table1;
    create_table(&table1, "Table 1", 3, 4);
    table1.data[0][0] = 1;
    table1.data[0][1] = 2;
    table1.data[0][2] = 3;
    table1.data[0][3] = 4;
    table1.data[1][0] = 5;
    table1.data[1][1] = 6;
    table1.data[1][2] = 7;
    table1.data[1][3] = 8;
    table1.data[2][0] = 9;
    table1.data[2][1] = 10;
    table1.data[2][2] = 11;
    table1.data[2][3] = 12;
    print_table(&table1);
    delete_table(&table1);

    Table table2;
    create_table(&table2, "Table 2", 2, 3);
    table2.data[0][0] = 1;
    table2.data[0][1] = 2;
    table2.data[0][2] = 3;
    table2.data[1][0] = 4;
    table2.data[1][1] = 5;
    table2.data[1][2] = 6;
    print_table(&table2);
    delete_table(&table2);

    return 0;
}