//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 5
#define N 3
#define P 2

typedef struct {
    int rows;
    int cols;
    int elems[M][N];
} Matrix;

Matrix init_matrix(void) {
    Matrix m;
    m.rows = M;
    m.cols = N;
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            m.elems[i][j] = i * j;
        }
    }
    return m;
}

Matrix mult_matrix(Matrix A, Matrix B) {
    Matrix C;
    C.rows = A.rows;
    C.cols = B.cols;
    for (int i = 0; i < C.rows; i++) {
        for (int j = 0; j < C.cols; j++) {
            int sum = 0;
            for (int k = 0; k < A.cols; k++) {
                sum += A.elems[i][k] * B.elems[k][j];
            }
            C.elems[i][j] = sum;
        }
    }
    return C;
}

Matrix transpose_matrix(Matrix A) {
    Matrix B;
    B.rows = A.cols;
    B.cols = A.rows;
    for (int i = 0; i < B.rows; i++) {
        for (int j = 0; j < B.cols; j++) {
            int sum = 0;
            for (int k = 0; k < A.cols; k++) {
                sum += A.elems[i][k] * A.elems[k][j];
            }
            B.elems[i][j] = sum;
        }
    }
    return B;
}

int main(void) {
    Matrix A = init_matrix();
    Matrix B = init_matrix();
    Matrix C = mult_matrix(A, B);
    Matrix D = transpose_matrix(C);
    for (int i = 0; i < D.rows; i++) {
        for (int j = 0; j < D.cols; j++) {
            printf("%d ", D.elems[i][j]);
        }
        printf("\n");
    }
    return 0;
}