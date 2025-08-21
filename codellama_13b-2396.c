//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: portable
// Matrix operations example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MATRIX_SIZE 100

typedef struct {
    int rows;
    int cols;
    int** matrix;
} Matrix;

// Function to create a matrix of size rows x cols
Matrix* createMatrix(int rows, int cols) {
    Matrix* m = malloc(sizeof(Matrix));
    m->rows = rows;
    m->cols = cols;
    m->matrix = malloc(rows * cols * sizeof(int));
    return m;
}

// Function to print a matrix
void printMatrix(Matrix* m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("%d ", m->matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
Matrix* addMatrices(Matrix* m1, Matrix* m2) {
    Matrix* m3 = createMatrix(m1->rows, m1->cols);
    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m1->cols; j++) {
            m3->matrix[i][j] = m1->matrix[i][j] + m2->matrix[i][j];
        }
    }
    return m3;
}

// Function to multiply two matrices
Matrix* multiplyMatrices(Matrix* m1, Matrix* m2) {
    Matrix* m3 = createMatrix(m1->rows, m2->cols);
    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m2->cols; j++) {
            m3->matrix[i][j] = 0;
            for (int k = 0; k < m1->cols; k++) {
                m3->matrix[i][j] += m1->matrix[i][k] * m2->matrix[k][j];
            }
        }
    }
    return m3;
}

int main() {
    Matrix* m1 = createMatrix(2, 3);
    m1->matrix[0][0] = 1;
    m1->matrix[0][1] = 2;
    m1->matrix[0][2] = 3;
    m1->matrix[1][0] = 4;
    m1->matrix[1][1] = 5;
    m1->matrix[1][2] = 6;

    Matrix* m2 = createMatrix(3, 2);
    m2->matrix[0][0] = 7;
    m2->matrix[0][1] = 8;
    m2->matrix[1][0] = 9;
    m2->matrix[1][1] = 10;
    m2->matrix[2][0] = 11;
    m2->matrix[2][1] = 12;

    Matrix* m3 = addMatrices(m1, m2);
    printMatrix(m3);

    Matrix* m4 = multiplyMatrices(m1, m2);
    printMatrix(m4);

    freeMatrix(m1);
    freeMatrix(m2);
    freeMatrix(m3);
    freeMatrix(m4);

    return 0;
}

void freeMatrix(Matrix* m) {
    free(m->matrix);
    free(m);
}