//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA_SIZE 1000

typedef struct {
    char *name;
    int num_rows;
    int num_cols;
    char **data;
} table_t;

void create_table(table_t *table, char *name, int num_rows, int num_cols) {
    table->name = strdup(name);
    table->num_rows = num_rows;
    table->num_cols = num_cols;
    table->data = (char **)malloc(num_rows * sizeof(char *));
    for (int i = 0; i < num_rows; i++) {
        table->data[i] = (char *)malloc(num_cols * MAX_DATA_SIZE);
        memset(table->data[i], 0, num_cols * MAX_DATA_SIZE);
    }
}

void insert_row(table_t *table, int row, char *data) {
    strcat(table->data[row], data);
}

void delete_row(table_t *table, int row) {
    memset(table->data[row], 0, table->num_cols * MAX_DATA_SIZE);
}

void update_row(table_t *table, int row, char *data) {
    strcpy(table->data[row], data);
}

void print_table(table_t *table) {
    printf("Table name: %s\n", table->name);
    printf("Number of rows: %d\n", table->num_rows);
    printf("Number of columns: %d\n", table->num_cols);
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            printf("%s ", table->data[i]);
        }
        printf("\n");
    }
}

int main() {
    table_t table;
    create_table(&table, "my_table", 3, 3);
    insert_row(&table, 0, "1 2 3");
    insert_row(&table, 1, "4 5 6");
    insert_row(&table, 2, "7 8 9");
    print_table(&table);
    delete_row(&table, 1);
    update_row(&table, 0, "a b c");
    print_table(&table);
    return 0;
}