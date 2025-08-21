//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 1000

typedef struct {
    int row;
    int col;
    int value;
} cell;

cell matrix[MAX_ROWS][MAX_COLS];
int row_count, col_count;

void initialize_matrix() {
    row_count = 0;
    col_count = 0;
    memset(matrix, 0, sizeof(matrix));
}

void add_cell(int row, int col, int value) {
    if (row > row_count) {
        row_count = row;
    }
    if (col > col_count) {
        col_count = col;
    }
    matrix[row][col].row = row;
    matrix[row][col].col = col;
    matrix[row][col].value = value;
}

void print_matrix() {
    int i, j;
    for (i = 0; i <= row_count; i++) {
        for (j = 0; j <= col_count; j++) {
            if (matrix[i][j].value!= 0) {
                printf("(%d,%d) = %d\n", matrix[i][j].row, matrix[i][j].col, matrix[i][j].value);
            }
        }
    }
}

int main() {
    int i, j, value;

    initialize_matrix();

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            value = i * j;
            add_cell(i, j, value);
        }
    }

    print_matrix();

    return 0;
}