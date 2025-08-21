//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct {
    int rows;
    int cols;
    int data[MAX_SIZE][MAX_SIZE];
} Matrix;

void init_matrix(Matrix* m, int rows, int cols) {
    m->rows = rows;
    m->cols = cols;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            m->data[i][j] = rand() % 10; // Random numbers from 0 to 9
        }
    }
}

void print_matrix(Matrix* m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("%d ", m->data[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

Matrix add_matrices(Matrix* a, Matrix* b) {
    if (a->rows != b->rows || a->cols != b->cols) {
        fprintf(stderr, "Error: Matrices dimensions do not match for addition.\n");
        exit(EXIT_FAILURE);
    }
    
    Matrix result;
    result.rows = a->rows;
    result.cols = a->cols;

    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < a->cols; j++) {
            result.data[i][j] = a->data[i][j] + b->data[i][j];
        }
    }
    return result;
}

Matrix multiply_matrices(Matrix* a, Matrix* b) {
    if (a->cols != b->rows) {
        fprintf(stderr, "Error: Matrices dimensions do not match for multiplication.\n");
        exit(EXIT_FAILURE);
    }

    Matrix result;
    result.rows = a->rows;
    result.cols = b->cols;

    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            result.data[i][j] = 0;
            for (int k = 0; k < a->cols; k++) {
                result.data[i][j] += a->data[i][k] * b->data[k][j];
            }
        }
    }
    return result;
}

Matrix transpose_matrix(Matrix* m) {
    Matrix result;
    result.rows = m->cols;
    result.cols = m->rows;

    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            result.data[j][i] = m->data[i][j];
        }
    }
    return result;
}

int main() {
    srand(time(NULL));

    Matrix a, b, sum, product, transposed;

    init_matrix(&a, 3, 3);
    init_matrix(&b, 3, 3);
    
    printf("Matrix A:\n");
    print_matrix(&a);
    
    printf("Matrix B:\n");
    print_matrix(&b);
    
    sum = add_matrices(&a, &b);
    printf("Sum of Matrices A and B:\n");
    print_matrix(&sum);
    
    product = multiply_matrices(&a, &b);
    printf("Product of Matrices A and B:\n");
    print_matrix(&product);

    transposed = transpose_matrix(&a);
    printf("Transpose of Matrix A:\n");
    print_matrix(&transposed);

    return 0;
}