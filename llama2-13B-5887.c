//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some constants and function prototypes
#define MAX_ROWS 10
#define MAX_COLS 10
#define MATRIX_NULL (0)
#define MATRIX_INVALID (-1)

typedef struct {
    int rows;
    int cols;
    int **data;
} matrix_t;

// Function to initialize a matrix with random values
matrix_t *init_matrix(int rows, int cols) {
    matrix_t *mat = malloc(sizeof(matrix_t));
    mat->rows = rows;
    mat->cols = cols;
    mat->data = malloc(sizeof(int *) * rows);
    for (int i = 0; i < rows; i++) {
        mat->data[i] = malloc(sizeof(int) * cols);
        for (int j = 0; j < cols; j++) {
            mat->data[i][j] = rand() % 10;
        }
    }
    return mat;
}

// Function to perform matrix multiplication
matrix_t *matrix_mult(matrix_t *a, matrix_t *b) {
    int rows_a = a->rows;
    int cols_a = a->cols;
    int rows_b = b->rows;
    int cols_b = b->cols;
    matrix_t *result = malloc(sizeof(matrix_t));
    result->rows = rows_a * rows_b;
    result->cols = cols_a * cols_b;
    result->data = malloc(sizeof(int *) * result->rows);
    for (int i = 0; i < result->rows; i++) {
        result->data[i] = malloc(sizeof(int) * result->cols);
        for (int j = 0; j < result->cols; j++) {
            int sum = 0;
            for (int k = 0; k < rows_a; k++) {
                for (int l = 0; l < cols_a; l++) {
                    sum += a->data[k][l] * b->data[l][j];
                }
            }
            result->data[i][j] = sum;
        }
    }
    return result;
}

// Function to perform matrix addition
matrix_t *matrix_add(matrix_t *a, matrix_t *b) {
    int rows_a = a->rows;
    int cols_a = a->cols;
    int rows_b = b->rows;
    int cols_b = b->cols;
    matrix_t *result = malloc(sizeof(matrix_t));
    result->rows = rows_a + rows_b;
    result->cols = cols_a + cols_b;
    result->data = malloc(sizeof(int *) * result->rows);
    for (int i = 0; i < result->rows; i++) {
        result->data[i] = malloc(sizeof(int) * result->cols);
        for (int j = 0; j < result->cols; j++) {
            if (i < rows_a) {
                result->data[i][j] = a->data[i][j];
            } else {
                result->data[i][j] = b->data[i - rows_a][j];
            }
        }
    }
    return result;
}

int main() {
    matrix_t *a = init_matrix(5, 5);
    matrix_t *b = init_matrix(3, 4);
    matrix_t *c = matrix_mult(a, b);
    matrix_t *d = matrix_add(a, b);

    printf("Matrix A: \n");
    print_matrix(a);
    printf("\nMatrix B: \n");
    print_matrix(b);
    printf("\nMatrix C: \n");
    print_matrix(c);
    printf("\nMatrix D: \n");
    print_matrix(d);

    free(a);
    free(b);
    free(c);
    free(d);
    return 0;
}

void print_matrix(matrix_t *mat) {
    for (int i = 0; i < mat->rows; i++) {
        for (int j = 0; j < mat->cols; j++) {
            printf("%d ", mat->data[i][j]);
        }
        printf("\n");
    }
}