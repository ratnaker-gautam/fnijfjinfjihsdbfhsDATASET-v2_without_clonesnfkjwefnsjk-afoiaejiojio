//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_DATA 1000

typedef struct {
    char *data;
    int rows;
    int cols;
} Table;

void init_table(Table *table) {
    table->data = NULL;
    table->rows = 0;
    table->cols = 0;
}

void free_table(Table *table) {
    if (table->data!= NULL) {
        free(table->data);
        table->data = NULL;
    }
}

void add_row(Table *table, char *row) {
    if (table->data == NULL) {
        table->data = (char *) malloc(strlen(row) + 1);
        strcpy(table->data, row);
        table->rows = 1;
        table->cols = strlen(row);
    } else {
        table->data = (char *) realloc(table->data, strlen(table->data) + strlen(row) + 1);
        strcat(table->data, row);
        table->rows++;
    }
}

void add_col(Table *table, char *col) {
    if (table->data == NULL) {
        table->data = (char *) malloc(strlen(col) + 1);
        strcpy(table->data, col);
        table->rows = 1;
        table->cols = strlen(col);
    } else {
        table->cols += strlen(col);
        table->data = (char *) realloc(table->data, strlen(table->data) + strlen(col) + 1);
        strcat(table->data, col);
    }
}

void print_table(Table *table) {
    int i, j;
    for (i = 0; i < table->rows; i++) {
        for (j = 0; j < table->cols; j++) {
            printf("%c", table->data[i * table->cols + j]);
        }
        printf("\n");
    }
}

int main() {
    Table table;
    init_table(&table);
    add_row(&table, "The quick brown fox jumps over the lazy dog.");
    add_col(&table, "The cat sat on the mat.");
    add_col(&table, "The cow jumped over the moon.");
    print_table(&table);
    free_table(&table);
    return 0;
}