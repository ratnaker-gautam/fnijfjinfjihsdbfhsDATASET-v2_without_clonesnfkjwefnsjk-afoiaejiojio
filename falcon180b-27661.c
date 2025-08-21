//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_NUM_ROWS 100
#define MAX_NUM_COLS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int num_rows;
    int num_cols;
} table_t;

void create_table(table_t *table, char *name, int num_rows, int num_cols) {
    strcpy(table->name, name);
    table->num_rows = num_rows;
    table->num_cols = num_cols;
}

void print_table(table_t *table) {
    printf("Table name: %s\n", table->name);
    printf("Number of rows: %d\n", table->num_rows);
    printf("Number of columns: %d\n", table->num_cols);
}

void insert_row(table_t *table, int row_num, char *data) {
    printf("Inserting row %d...\n", row_num);
    printf("Row data: %s\n", data);
}

void update_row(table_t *table, int row_num, char *data) {
    printf("Updating row %d...\n", row_num);
    printf("New row data: %s\n", data);
}

void delete_row(table_t *table, int row_num) {
    printf("Deleting row %d...\n", row_num);
}

void select_row(table_t *table, int row_num) {
    printf("Selecting row %d...\n", row_num);
}

int main() {
    table_t my_table;
    create_table(&my_table, "my_table", 5, 3);

    insert_row(&my_table, 1, "John");
    insert_row(&my_table, 2, "Jane");
    insert_row(&my_table, 3, "Bob");
    insert_row(&my_table, 4, "Alice");
    insert_row(&my_table, 5, "Charlie");

    update_row(&my_table, 2, "Jasmine");

    delete_row(&my_table, 4);

    select_row(&my_table, 1);
    select_row(&my_table, 3);

    print_table(&my_table);

    return 0;
}