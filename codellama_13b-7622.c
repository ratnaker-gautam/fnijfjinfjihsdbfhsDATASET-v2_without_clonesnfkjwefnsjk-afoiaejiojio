//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: ephemeral
// Matrix Operations Example Program

#include <stdio.h>
#include <stdlib.h>

// Define the matrix structure
typedef struct {
    int rows;
    int cols;
    int** data;
} Matrix;

// Function to create a new matrix
Matrix* createMatrix(int rows, int cols) {
    Matrix* m = malloc(sizeof(Matrix));
    m->rows = rows;
    m->cols = cols;
    m->data = malloc(sizeof(int*) * rows);
    for (int i = 0; i < rows; i++) {
        m->data[i] = malloc(sizeof(int) * cols);
    }
    return m;
}

// Function to print a matrix
void printMatrix(Matrix* m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("%d ", m->data[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
Matrix* addMatrices(Matrix* m1, Matrix* m2) {
    Matrix* m3 = createMatrix(m1->rows, m1->cols);
    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m1->cols; j++) {
            m3->data[i][j] = m1->data[i][j] + m2->data[i][j];
        }
    }
    return m3;
}

// Function to multiply two matrices
Matrix* multiplyMatrices(Matrix* m1, Matrix* m2) {
    Matrix* m3 = createMatrix(m1->rows, m2->cols);
    for (int i = 0; i < m1->rows; i++) {
        for (int j = 0; j < m2->cols; j++) {
            m3->data[i][j] = 0;
            for (int k = 0; k < m1->cols; k++) {
                m3->data[i][j] += m1->data[i][k] * m2->data[k][j];
            }
        }
    }
    return m3;
}

int main() {
    // Create two matrices
    Matrix* m1 = createMatrix(2, 3);
    Matrix* m2 = createMatrix(2, 3);

    // Initialize the matrices with some values
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            m1->data[i][j] = i * j;
            m2->data[i][j] = j * i;
        }
    }

    // Print the matrices
    printf("Matrix 1:\n");
    printMatrix(m1);
    printf("Matrix 2:\n");
    printMatrix(m2);

    // Add the matrices
    Matrix* m3 = addMatrices(m1, m2);
    printf("Addition of Matrix 1 and Matrix 2:\n");
    printMatrix(m3);

    // Multiply the matrices
    Matrix* m4 = multiplyMatrices(m1, m2);
    printf("Multiplication of Matrix 1 and Matrix 2:\n");
    printMatrix(m4);

    // Free the matrices
    freeMatrix(m1);
    freeMatrix(m2);
    freeMatrix(m3);
    freeMatrix(m4);

    return 0;
}

void freeMatrix(Matrix* m) {
    for (int i = 0; i < m->rows; i++) {
        free(m->data[i]);
    }
    free(m->data);
    free(m);
}