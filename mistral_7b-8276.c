//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ROWS 10
#define COLS 10
#define KEY 32

typedef struct {
    int row;
    int col;
} Point;

int matrix_binary_search(int matrix[ROWS][COLS], int target, Point *result) {
    int i = 0;
    int j = COLS - 1;
    int mid_row, mid_col;
    int mid_value;

    while (i <= ROWS - 1 && j >= 0) {
        mid_row = floor(i + (double) (ROWS - 1) / 2);
        mid_col = floor(j + (double) (COLS - 1) / 2);

        if (matrix[mid_row][mid_col] == target) {
            result->row = mid_row;
            result->col = mid_col;
            return 1;
        } else if (matrix[mid_row][mid_col] < target) {
            i = mid_row + 1;
        } else {
            j = mid_col - 1;
        }

        mid_value = matrix[mid_row][mid_col];

        if (pow(2, log2(ROWS * COLS)) <= (j - i + 1)) {
            i = mid_row + 1;
            j = 0;
        }
    }

    return 0;
}

int main() {
    int matrix[ROWS][COLS];
    int i, j;
    Point result;

    // Initialize matrix with random values
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 100;
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Search for a key value in the matrix
    if (matrix_binary_search(matrix, KEY, &result)) {
        printf("Key found at row %d, column %d.\n", result.row, result.col);
    } else {
        printf("Key not found.\n");
    }

    return 0;
}