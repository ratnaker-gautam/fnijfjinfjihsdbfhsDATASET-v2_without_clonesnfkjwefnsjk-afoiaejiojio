//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 100
#define MAX_COLS 50

typedef struct {
    char data[MAX_ROWS][MAX_COLS];
    int num_rows;
    int num_cols;
} table;

table *create_table() {
    table *t = (table *) malloc(sizeof(table));
    if (t == NULL) {
        printf("Error: could not allocate memory for table\n");
        exit(1);
    }
    t->num_rows = 0;
    t->num_cols = 0;
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            t->data[i][j] = '\0';
        }
    }
    return t;
}

void destroy_table(table *t) {
    free(t);
}

void add_row(table *t, char *row_data) {
    if (t->num_rows == MAX_ROWS) {
        printf("Error: table is full\n");
        return;
    }
    int row_len = strlen(row_data);
    if (row_len > MAX_COLS) {
        printf("Error: row is too long\n");
        return;
    }
    for (int i = 0; i < row_len; i++) {
        t->data[t->num_rows][i] = row_data[i];
    }
    t->num_rows++;
}

void print_table(table *t) {
    for (int i = 0; i < t->num_rows; i++) {
        for (int j = 0; j < t->num_cols; j++) {
            printf("%c", t->data[i][j]);
        }
        printf("\n");
    }
}

int main() {
    table *t = create_table();
    add_row(t, "John");
    add_row(t, "Doe");
    add_row(t, "Jane");
    add_row(t, "Smith");
    print_table(t);
    destroy_table(t);
    return 0;
}