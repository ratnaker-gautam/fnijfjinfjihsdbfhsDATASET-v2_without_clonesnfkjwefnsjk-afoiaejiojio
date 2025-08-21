//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000
#define MAX_DATA_SIZE 1000

typedef struct {
    char *name;
    int num_rows;
    int num_cols;
    char data[MAX_DATA_SIZE][MAX_COLS];
} Table;

void create_table(Table *table, char *name, int num_rows, int num_cols) {
    table->name = name;
    table->num_rows = num_rows;
    table->num_cols = num_cols;
}

void add_row(Table *table, int row_num, char *data) {
    int col_num = 0;
    char *row_data = table->data[row_num];
    while ((col_num < table->num_cols) && (strlen(data) > 0)) {
        int len = strlen(data);
        if (len > MAX_COLS - col_num) {
            len = MAX_COLS - col_num;
        }
        strncpy(row_data + col_num, data, len);
        data += len;
        col_num += len;
    }
    row_data[col_num] = '\0';
}

void print_table(Table *table) {
    printf("Table: %s\n", table->name);
    printf("Number of rows: %d\n", table->num_rows);
    printf("Number of columns: %d\n", table->num_cols);
    for (int i = 0; i < table->num_rows; i++) {
        printf("Row %d:\n", i+1);
        for (int j = 0; j < table->num_cols; j++) {
            printf("%s\t", table->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Table table1;
    create_table(&table1, "table1", 3, 3);
    add_row(&table1, 0, "row1 col1\trow1 col2\trow1 col3");
    add_row(&table1, 1, "row2 col1\trow2 col2\trow2 col3");
    add_row(&table1, 2, "row3 col1\trow3 col2\trow3 col3");
    print_table(&table1);

    Table table2;
    create_table(&table2, "table2", 2, 2);
    add_row(&table2, 0, "row1 col1\trow1 col2");
    add_row(&table2, 1, "row2 col1\trow2 col2");
    print_table(&table2);

    return 0;
}