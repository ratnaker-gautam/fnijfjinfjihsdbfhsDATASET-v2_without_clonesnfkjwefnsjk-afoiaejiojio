//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

typedef struct {
    float m[SIZE][SIZE];
} Matrix;

void print_matrix(const Matrix *matrix) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j)
            printf("%.2f ", matrix->m[i][j]);
        printf("\n");
    }
}

Matrix add_matrices(const Matrix *A, const Matrix *B) {
    Matrix C;

    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            C.m[i][j] = A->m[i][j] + B->m[i][j];

    return C;
}

Matrix subtract_matrices(const Matrix *A, const Matrix *B) {
    Matrix C;

    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            C.m[i][j] = A->m[i][j] - B->m[i][j];

    return C;
}

Matrix multiply_matrices(const Matrix *A, const Matrix *B) {
    Matrix C;

    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            C.m[i][j] = 0;
            for (int k = 0; k < SIZE; ++k)
                C.m[i][j] += A->m[i][k] * B->m[k][j];
        }
    }

    return C;
}

int main() {
    Matrix A, B, C, D;

    A.m[0][0] = 1.0; A.m[0][1] = 2.0; A.m[0][2] = 3.0;
    A.m[1][0] = 4.0; A.m[1][1] = 5.0; A.m[1][2] = 6.0;
    A.m[2][0] = 7.0; A.m[2][1] = 8.0; A.m[2][2] = 9.0;

    B.m[0][0] = 1.0; B.m[0][1] = -1.0; B.m[0][2] = 1.0;
    B.m[1][0] = -1.0; B.m[1][1] = 2.0; B.m[1][2] = -1.0;
    B.m[2][0] = 1.0; B.m[2][1] = -1.0; B.m[2][2] = 1.0;

    print_matrix(&A);
    printf("\n");

    print_matrix(&B);
    printf("\n");

    C = add_matrices(&A, &B);
    print_matrix(&C);
    printf("\n");

    D = subtract_matrices(&A, &B);
    print_matrix(&D);
    printf("\n");

    C = multiply_matrices(&A, &B);
    print_matrix(&C);
    printf("\n");

    return 0;
}