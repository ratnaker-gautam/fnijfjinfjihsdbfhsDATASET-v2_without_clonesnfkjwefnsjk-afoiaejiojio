//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_ELEMENTS (MAX_ROWS * MAX_COLS)

typedef struct {
    int rows;
    int cols;
    int elements[MAX_ELEMENTS];
} Matrix;

void print_matrix(Matrix *matrix) {
    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            printf("%d ", matrix->elements[i * matrix->cols + j]);
        }
        printf("\n");
    }
}

void transpose_matrix(Matrix *matrix) {
    Matrix temp = {0};
    temp.rows = matrix->cols;
    temp.cols = matrix->rows;

    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            temp.elements[j * temp.cols + i] = matrix->elements[i * matrix->cols + j];
        }
    }

    memcpy(matrix, &temp, sizeof(Matrix));
}

int main() {
    Matrix matrix = {0};
    matrix.rows = 3;
    matrix.cols = 4;

    int elements[MAX_ELEMENTS] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    memcpy(matrix.elements, elements, sizeof(int) * MAX_ELEMENTS);

    print_matrix(&matrix);

    transpose_matrix(&matrix);

    print_matrix(&matrix);

    return 0;
}