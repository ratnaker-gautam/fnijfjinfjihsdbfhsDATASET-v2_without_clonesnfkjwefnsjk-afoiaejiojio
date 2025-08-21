//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10 // Maximum size of the matrix

// Structure to hold matrix and its dimensions
typedef struct {
    int rows;
    int cols;
    int data[MAX_SIZE][MAX_SIZE];
} Matrix;

// Function to create and initialize a matrix
void createMatrix(Matrix *m, int rows, int cols) {
    m->rows = rows;
    m->cols = cols;
    printf("Creating a %dx%d matrix!\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            m->data[i][j] = rand() % 10; // Assign random values from 0 to 9
        }
    }
}

// Function to display the matrix
void displayMatrix(const Matrix *m) {
    printf("Matrix (%dx%d):\n", m->rows, m->cols);
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            printf("%d ", m->data[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
Matrix addMatrices(const Matrix *m1, const Matrix *m2) {
    if (m1->rows != m2->rows || m1->cols != m2->cols) {
        printf("Matrices must have the same dimensions for addition!\n");
        exit(1);
    }

    Matrix result;
    result.rows = m1->rows;
    result.cols = m1->cols;

    for (int i = 0; i < result.rows; i++) {
        for (int j = 0; j < result.cols; j++) {
            result.data[i][j] = m1->data[i][j] + m2->data[i][j];
        }
    }
    return result;
}

// Function to multiply two matrices
Matrix multiplyMatrices(const Matrix *m1, const Matrix *m2) {
    if (m1->cols != m2->rows) {
        printf("Invalid dimensions for multiplication!\n");
        exit(1);
    }

    Matrix result;
    result.rows = m1->rows;
    result.cols = m2->cols;

    for (int i = 0; i < result.rows; i++) {
        for (int j = 0; j < result.cols; j++) {
            result.data[i][j] = 0; // Initialize to zero
            for (int k = 0; k < m1->cols; k++) {
                result.data[i][j] += m1->data[i][k] * m2->data[k][j];
            }
        }
    }
    return result;
}

// Function to transpose a matrix
Matrix transposeMatrix(const Matrix *m) {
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
    srand((unsigned int)time(NULL)); // Seed for random number generation

    // Creating first matrix
    Matrix matrixA;
    createMatrix(&matrixA, 3, 3);
    displayMatrix(&matrixA);

    // Creating second matrix
    Matrix matrixB;
    createMatrix(&matrixB, 3, 3);
    displayMatrix(&matrixB);

    // Adding matrices
    Matrix sum = addMatrices(&matrixA, &matrixB);
    printf("Sum of the matrices:\n");
    displayMatrix(&sum);

    // Multiplying matrices
    Matrix matrixC;
    createMatrix(&matrixC, 3, 2);
    displayMatrix(&matrixC);
    Matrix product = multiplyMatrices(&matrixA, &matrixC);
    printf("Product of the matrices:\n");
    displayMatrix(&product);

    // Transposing the first matrix
    Matrix transpose = transposeMatrix(&matrixA);
    printf("Transpose of the first matrix:\n");
    displayMatrix(&transpose);

    return 0;
}