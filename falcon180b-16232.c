//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
    char **data;
    int num_rows;
    int num_cols;
} Table;

void create_table(Table *table) {
    table->data = (char **)malloc(MAX_ROWS * sizeof(char *));
    table->num_rows = 0;
    table->num_cols = 0;
}

void add_row(Table *table, char *row_data) {
    int row_len = strlen(row_data);
    if (row_len > 0) {
        int num_cols = 0;
        char *col_data = strtok(row_data, ",");
        while (col_data!= NULL) {
            table->data[table->num_rows] = (char *)malloc((row_len + 1) * sizeof(char));
            strcpy(table->data[table->num_rows], col_data);
            table->num_cols = (num_cols > table->num_cols)? num_cols : table->num_cols;
            table->num_rows++;
            col_data = strtok(NULL, ",");
            num_cols++;
        }
    }
}

void print_table(Table *table) {
    int i, j;
    for (i = 0; i < table->num_rows; i++) {
        for (j = 0; j < table->num_cols; j++) {
            printf("%s ", table->data[i]);
        }
        printf("\n");
    }
}

int main() {
    Table table;
    create_table(&table);

    add_row(&table, "John,Doe,25");
    add_row(&table, "Jane,Doe,30");
    add_row(&table, "Bob,Smith,40");

    print_table(&table);

    for (int i = 0; i < table.num_rows; i++) {
        free(table.data[i]);
    }
    free(table.data);

    return 0;
}