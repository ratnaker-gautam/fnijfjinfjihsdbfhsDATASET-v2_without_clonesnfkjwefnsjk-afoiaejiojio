//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

// Structure to represent a matrix
typedef struct {
    int rows;
    int cols;
    int *data;
} matrix_t;

// Function to create a matrix with random values
matrix_t *random_matrix(int rows, int cols) {
    matrix_t *mat = malloc(sizeof(matrix_t));
    mat->rows = rows;
    mat->cols = cols;
    mat->data = malloc(sizeof(int) * rows * cols);
    for (int i = 0; i < rows * cols; i++) {
        mat->data[i] = rand() % MAGIC_NUMBER;
    }
    return mat;
}

// Function to perform matrix multiplication
matrix_t *matrix_multiply(matrix_t *a, matrix_t *b) {
    matrix_t *c = malloc(sizeof(matrix_t));
    c->rows = a->rows * b->cols;
    c->cols = a->cols * b->rows;
    c->data = malloc(sizeof(int) * c->rows * c->cols);
    for (int i = 0; i < c->rows * c->cols; i++) {
        int sum = 0;
        for (int j = 0; j < a->rows; j++) {
            for (int k = 0; k < b->cols; k++) {
                sum += a->data[j * a->cols + k] * b->data[k * b->rows + i];
            }
        }
        c->data[i] = sum;
    }
    return c;
}

// Function to perform matrix addition
matrix_t *matrix_add(matrix_t *a, matrix_t *b) {
    matrix_t *c = malloc(sizeof(matrix_t));
    c->rows = a->rows;
    c->cols = a->cols;
    c->data = malloc(sizeof(int) * c->rows * c->cols);
    for (int i = 0; i < c->rows * c->cols; i++) {
        c->data[i] = a->data[i] + b->data[i];
    }
    return c;
}

int main() {
    srand(time(NULL));
    matrix_t *a = random_matrix(10, 10);
    matrix_t *b = random_matrix(10, 10);
    matrix_t *c = matrix_multiply(a, b);
    matrix_t *d = matrix_add(a, b);
    printf("Matrix multiplication result:\n");
    print_matrix(c);
    printf("\nMatrix addition result:\n");
    print_matrix(d);
    free(c);
    free(d);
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