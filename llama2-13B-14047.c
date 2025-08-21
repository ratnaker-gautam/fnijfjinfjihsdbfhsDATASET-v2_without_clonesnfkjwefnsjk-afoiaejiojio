//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define M 10 // Matrix size
#define N 10 // Number of elements in each row and column

// Define a structure for a matrix
typedef struct {
    int rows;
    int cols;
    int data[M][N];
} matrix;

// Function to print a matrix
void print_matrix(matrix *m) {
    int i, j;
    for (i = 0; i < m->rows; i++) {
        for (j = 0; j < m->cols; j++) {
            printf("%d ", m->data[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
matrix add_matrices(matrix *m1, matrix *m2) {
    matrix result;
    int i, j;

    result.rows = m1->rows;
    result.cols = m2->cols;
    for (i = 0; i < result.rows; i++) {
        for (j = 0; j < result.cols; j++) {
            result.data[i][j] = m1->data[i][j] + m2->data[i][j];
        }
    }
    return result;
}

// Function to multiply a matrix by a scalar
matrix scalar_multiply(matrix *m, int scalar) {
    matrix result;
    int i, j;

    result.rows = m->rows;
    result.cols = m->cols;
    for (i = 0; i < result.rows; i++) {
        for (j = 0; j < result.cols; j++) {
            result.data[i][j] = m->data[i][j] * scalar;
        }
    }
    return result;
}

int main() {
    matrix m1, m2, result;

    // Initialize matrix 1
    m1.rows = 3;
    m1.cols = 3;
    m1.data[0][0] = 1;
    m1.data[0][1] = 2;
    m1.data[0][2] = 3;
    m1.data[1][0] = 4;
    m1.data[1][1] = 5;
    m1.data[1][2] = 6;
    m1.data[2][0] = 7;
    m1.data[2][1] = 8;
    m1.data[2][2] = 9;

    // Initialize matrix 2
    m2.rows = 3;
    m2.cols = 3;
    m2.data[0][0] = 10;
    m2.data[0][1] = 11;
    m2.data[0][2] = 12;
    m2.data[1][0] = 13;
    m2.data[1][1] = 14;
    m2.data[1][2] = 15;
    m2.data[2][0] = 16;
    m2.data[2][1] = 17;
    m2.data[2][2] = 18;

    // Add matrices
    result = add_matrices(&m1, &m2);

    // Print result
    print_matrix(&result);

    // Multiply matrix by scalar
    result = scalar_multiply(&result, 2);

    // Print result
    print_matrix(&result);

    return 0;
}