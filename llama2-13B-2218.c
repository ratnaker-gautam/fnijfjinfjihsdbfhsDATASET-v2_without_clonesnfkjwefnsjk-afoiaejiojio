//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MATRIX_ROWS 5
#define MATRIX_COLS 7

// Structure to represent a matrix
typedef struct {
    int rows;
    int cols;
    int *data;
} matrix_t;

// Function to initialize a matrix with random values
matrix_t *init_matrix(void) {
    matrix_t *mat = malloc(sizeof(matrix_t));
    mat->rows = MATRIX_ROWS;
    mat->cols = MATRIX_COLS;
    mat->data = malloc(mat->rows * mat->cols * sizeof(int));
    for (int i = 0; i < mat->rows; i++) {
        for (int j = 0; j < mat->cols; j++) {
            mat->data[i * mat->cols + j] = rand() % 10;
        }
    }
    return mat;
}

// Function to perform matrix multiplication
matrix_t *matrix_mult(matrix_t *a, matrix_t *b) {
    matrix_t *res = malloc(sizeof(matrix_t));
    res->rows = a->rows * b->cols;
    res->cols = a->cols * b->rows;
    res->data = malloc(res->rows * res->cols * sizeof(int));
    for (int i = 0; i < res->rows; i++) {
        for (int j = 0; j < res->cols; j++) {
            int sum = 0;
            for (int k = 0; k < a->rows; k++) {
                for (int l = 0; l < b->cols; l++) {
                    sum += a->data[i * a->cols + k] * b->data[k * b->rows + l];
                }
            }
            res->data[i * res->cols + j] = sum;
        }
    }
    return res;
}

// Function to perform matrix addition
matrix_t *matrix_add(matrix_t *a, matrix_t *b) {
    matrix_t *res = malloc(sizeof(matrix_t));
    res->rows = a->rows;
    res->cols = a->cols;
    res->data = malloc(res->rows * res->cols * sizeof(int));
    for (int i = 0; i < res->rows; i++) {
        for (int j = 0; j < res->cols; j++) {
            res->data[i * res->cols + j] = a->data[i * a->cols + j] + b->data[i * b->cols + j];
        }
    }
    return res;
}

int main(void) {
    matrix_t *a = init_matrix();
    matrix_t *b = init_matrix();
    matrix_t *c = matrix_mult(a, b);
    matrix_t *d = matrix_add(a, b);
    printf("Matrix A:\n");
    print_matrix(a);
    printf("\nMatrix B:\n");
    print_matrix(b);
    printf("\nMatrix C (product of A and B):\n");
    print_matrix(c);
    printf("\nMatrix D (sum of A and B):\n");
    print_matrix(d);
    return 0;
}

void print_matrix(matrix_t *mat) {
    for (int i = 0; i < mat->rows; i++) {
        for (int j = 0; j < mat->cols; j++) {
            printf("%d ", mat->data[i * mat->cols + j]);
        }
        printf("\n");
    }
}