//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 10

struct row {
    char *data[MAX_COLS];
};

struct table {
    struct row rows[MAX_ROWS];
    int num_rows;
    int num_cols;
};

void create_table(struct table *table, int num_rows, int num_cols) {
    table->num_rows = num_rows;
    table->num_cols = num_cols;
    for (int i = 0; i < num_rows; i++) {
        for (int j = 0; j < num_cols; j++) {
            table->rows[i].data[j] = malloc(100);
        }
    }
}

void destroy_table(struct table *table) {
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            free(table->rows[i].data[j]);
        }
    }
}

void insert_row(struct table *table, int row_index, char **data) {
    if (row_index >= table->num_rows) {
        return;
    }
    for (int i = 0; i < table->num_cols; i++) {
        strcpy(table->rows[row_index].data[i], data[i]);
    }
}

void print_table(struct table *table) {
    for (int i = 0; i < table->num_rows; i++) {
        for (int j = 0; j < table->num_cols; j++) {
            printf("%s ", table->rows[i].data[j]);
        }
        printf("\n");
    }
}

int main() {
    struct table table;
    create_table(&table, 3, 4);
    insert_row(&table, 0, (char *[]){"1", "2", "3", "4"});
    insert_row(&table, 1, (char *[]){"5", "6", "7", "8"});
    insert_row(&table, 2, (char *[]){"9", "10", "11", "12"});
    print_table(&table);
    destroy_table(&table);
    return 0;
}