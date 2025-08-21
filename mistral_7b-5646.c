//MISTRAL-7B DATASET v1.0 Category: Matrix operations ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int rows;
    int cols;
    int **matrix;
} Matrix;

Matrix createMatrix(int rows, int cols) {
    Matrix newMatrix;
    newMatrix.rows = rows;
    newMatrix.cols = cols;

    newMatrix.matrix = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        newMatrix.matrix[i] = (int *)calloc(cols, sizeof(int));
    }

    return newMatrix;
}

void printMatrix(Matrix matrix) {
    for (int i = 0; i < matrix.rows; i++) {
        for (int j = 0; j < matrix.cols; j++) {
            printf("%d ", matrix.matrix[i][j]);
        }
        printf("\n");
    }
}

Matrix addMatrices(Matrix firstMatrix, Matrix secondMatrix) {
    if (firstMatrix.rows != secondMatrix.rows || firstMatrix.cols != secondMatrix.cols) {
        printf("Error: Matrices must have the same dimensions to be added.\n");
        exit(1);
    }

    Matrix result = createMatrix(firstMatrix.rows, firstMatrix.cols);

    for (int i = 0; i < result.rows; i++) {
        for (int j = 0; j < result.cols; j++) {
            result.matrix[i][j] = firstMatrix.matrix[i][j] + secondMatrix.matrix[i][j];
        }
    }

    return result;
}

int main() {
    int m, n, p, q;
    printf("Enter the number of rows and columns for the first matrix: ");
    scanf("%d %d", &m, &n);

    Matrix firstMatrix = createMatrix(m, n);
    printf("Enter the elements of the first matrix:\n");

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &firstMatrix.matrix[i][j]);
        }
    }

    printf("Enter the number of rows and columns for the second matrix: ");
    scanf("%d %d", &p, &q);

    if (n != p) {
        printf("Error: Number of columns of the first matrix must be equal to the number of rows of the second matrix for matrix addition.\n");
        exit(1);
    }

    Matrix secondMatrix = createMatrix(p, q);
    printf("Enter the elements of the second matrix:\n");

    for (int i = 0; i < p; i++) {
        for (int j = 0; j < q; j++) {
            scanf("%d", &secondMatrix.matrix[i][j]);
        }
    }

    Matrix sumMatrix = addMatrices(firstMatrix, secondMatrix);

    printf("First Matrix:\n");
    printMatrix(firstMatrix);

    printf("Second Matrix:\n");
    printMatrix(secondMatrix);

    printf("Sum of the matrices:\n");
    printMatrix(sumMatrix);

    freeMatrix(&firstMatrix);
    freeMatrix(&secondMatrix);
    freeMatrix(&sumMatrix);

    return 0;
}

void freeMatrix(Matrix *matrix) {
    for (int i = 0; i < matrix->rows; i++) {
        free(matrix->matrix[i]);
    }
    free(matrix->matrix);
    free(matrix);
}