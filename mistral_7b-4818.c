//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: Dennis Ritchie
#include <stdio.h>
#define SIZE 3

typedef struct { float m[SIZE][SIZE]; } Matrix;

Matrix multiply(Matrix a, Matrix b) {
    Matrix result;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) {
            result.m[i][j] = 0;
            for (int k = 0; k < SIZE; k++)
                result.m[i][j] += a.m[i][k] * b.m[k][j];
        }
    return result;
}

Matrix transpose(Matrix a) {
    Matrix result;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            result.m[j][i] = a.m[i][j];
    return result;
}

int main() {
    Matrix a, b, c, d;

    a.m[0][0] = 1.0; a.m[0][1] = 2.0; a.m[0][2] = 3.0;
    a.m[1][0] = 4.0; a.m[1][1] = 5.0; a.m[1][2] = 6.0;
    a.m[2][0] = 7.0; a.m[2][1] = 8.0; a.m[2][2] = 9.0;

    b.m[0][0] = 1.0; b.m[0][1] = 1.0; b.m[0][2] = 1.0;
    b.m[1][0] = 2.0; b.m[1][1] = 2.0; b.m[1][2] = 2.0;
    b.m[2][0] = 3.0; b.m[2][1] = 3.0; b.m[2][2] = 3.0;

    c = multiply(a, b);
    printf("Product of matrices A and B:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            printf("%.2f ", c.m[i][j]);
        printf("\n");
    }

    d = transpose(a);
    printf("Transpose of matrix A:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            printf("%.2f ", d.m[i][j]);
        printf("\n");
    }

    return 0;
}