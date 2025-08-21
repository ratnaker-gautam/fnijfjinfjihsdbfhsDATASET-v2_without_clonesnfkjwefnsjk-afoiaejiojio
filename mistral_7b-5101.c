//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 3
#define HEIGHT 3

typedef struct {
    int data[WIDTH][HEIGHT];
} Matrix;

Matrix create_matrix() {
    Matrix mat;
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            mat.data[i][j] = rand() % 10;
        }
    }

    return mat;
}

void print_matrix(Matrix mat) {
    int i, j;

    printf("Matrix:\n");

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", mat.data[i][j]);
        }
        printf("\n");
    }
}

Matrix add_matrices(Matrix a, Matrix b) {
    Matrix result;
    int i, j;

    result = create_matrix();

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }

    return result;
}

Matrix multiply_matrices(Matrix a, Matrix b) {
    Matrix result;
    int i, j, k;

    result = create_matrix();

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            for (k = 0; k < HEIGHT; k++) {
                result.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }

    return result;
}

int main() {
    srand(time(NULL));

    Matrix A, B, C, D;

    A = create_matrix();
    B = create_matrix();

    printf("Matrix A:\n");
    print_matrix(A);

    printf("Matrix B:\n");
    print_matrix(B);

    C = add_matrices(A, B);
    printf("Sum of Matrices A and B:\n");
    print_matrix(C);

    D = multiply_matrices(A, B);
    printf("Product of Matrices A and B:\n");
    print_matrix(D);

    free_matrix(A);
    free_matrix(B);
    free_matrix(C);
    free_matrix(D);

    return 0;
}

void free_matrix(Matrix mat) {
    // Implement memory deallocation logic here
}