//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 4 // size of the matrix
#define N 4 // size of the matrix

// Structure to store the matrix elements
typedef struct {
    int elements[M][N];
} matrix;

// Function to initialize the matrix with random elements
void init_matrix(matrix *m) {
    int i, j;
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            m->elements[i][j] = rand() % 10;
        }
    }
}

// Function to perform matrix multiplication
matrix mult_matrices(matrix A, matrix B) {
    matrix C;
    int i, j, k;
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            C.elements[i][j] = 0;
            for (k = 0; k < M; k++) {
                C.elements[i][j] += A.elements[i][k] * B.elements[k][j];
            }
        }
    }
    return C;
}

// Function to perform matrix addition
matrix add_matrices(matrix A, matrix B) {
    matrix C;
    int i, j;
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            C.elements[i][j] = A.elements[i][j] + B.elements[i][j];
        }
    }
    return C;
}

int main() {
    matrix A, B, C;
    init_matrix(&A);
    init_matrix(&B);
    init_matrix(&C);

    // Perform matrix multiplication
    C = mult_matrices(A, B);
    printf("Multiplied matrices:\n");
    print_matrix(C);

    // Perform matrix addition
    C = add_matrices(A, B);
    printf("Added matrices:\n");
    print_matrix(C);

    return 0;
}

// Function to print the matrix elements
void print_matrix(matrix m) {
    int i, j;
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", m.elements[i][j]);
        }
        printf("\n");
    }
}