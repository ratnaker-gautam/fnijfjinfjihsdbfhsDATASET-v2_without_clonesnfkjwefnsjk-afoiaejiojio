//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3

typedef struct {
    int data[ROWS][COLS];
} Matrix;

void print_matrix(Matrix m) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            printf("%d ", m.data[i][j]);
        }
        printf("\n");
    }
}

Matrix add_matrices(Matrix a, Matrix b) {
    Matrix result;

    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }

    return result;
}

Matrix multiply_matrices(Matrix a, Matrix b) {
    Matrix result;

    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            result.data[i][j] = 0;
            for (int k = 0; k < COLS; ++k) {
                result.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }

    return result;
}

int main() {
    Matrix A, B, C, D;

    A.data[0][0] = 1; A.data[0][1] = 2; A.data[0][2] = 3;
    A.data[1][0] = 4; A.data[1][1] = 5; A.data[1][2] = 6;
    A.data[2][0] = 7; A.data[2][1] = 8; A.data[2][2] = 9;

    B.data[0][0] = 10; B.data[0][1] = 11; B.data[0][2] = 12;
    B.data[1][0] = 13; B.data[1][1] = 14; B.data[1][2] = 15;
    B.data[2][0] = 16; B.data[2][1] = 17; B.data[2][2] = 18;

    C = add_matrices(A, B);
    print_matrix(C);

    D = multiply_matrices(A, B);
    print_matrix(D);

    return 0;
}