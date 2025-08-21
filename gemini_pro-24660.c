//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct table {
    char* name;
    int num_cols;
    char** cols;
    int* col_types;
    int num_rows;
    char*** rows;
};

struct table* create_table(char* name, int num_cols, char** cols, int* col_types) {
    struct table* t = malloc(sizeof(struct table));
    t->name = name;
    t->num_cols = num_cols;
    t->cols = cols;
    t->col_types = col_types;
    t->num_rows = 0;
    t->rows = NULL;
    return t;
}

void add_row(struct table* t, char** row) {
    t->rows = realloc(t->rows, (t->num_rows + 1) * sizeof(char**));
    t->rows[t->num_rows] = row;
    t->num_rows++;
}

char* get_cell(struct table* t, int row, int col) {
    return t->rows[row][col];
}

void print_table(struct table* t) {
    printf("Table: %s\n", t->name);
    printf("Columns:\n");
    for (int i = 0; i < t->num_cols; i++) {
        printf("  %s (%d)\n", t->cols[i], t->col_types[i]);
    }
    printf("Rows:\n");
    for (int i = 0; i < t->num_rows; i++) {
        for (int j = 0; j < t->num_cols; j++) {
            printf("  %s", t->rows[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Create a table
    struct table* t = create_table("students", 3, (char*[]) {"id", "name", "age"}, (int[]) {1, 2, 1});

    // Add some rows
    add_row(t, (char*[]) {"1", "John", "20"});
    add_row(t, (char*[]) {"2", "Jane", "21"});
    add_row(t, (char*[]) {"3", "Bob", "22"});

    // Print the table
    print_table(t);

    // Get a cell value
    char* cell_value = get_cell(t, 1, 1);
    printf("Cell value: %s\n", cell_value);

    return 0;
}