//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

typedef int** Matrix;

// Function to calculate the size of the matrix
int CalculateMatrixSize(int row, int col) {
    int size;

    if (row <= 0 || col <= 0) {
        printf("Invalid matrix dimensions\n");
        exit(EXIT_FAILURE);
    }

    size = sizeof(int*) * row + sizeof(int) * row * col;
    return size;
}

// Function to allocate memory for a 1x1 matrix
Matrix AllocateMatrix(int row, int col) {
    int size;
    Matrix matrix;

    if (row * col == 1) {
        size = sizeof(int);
        matrix = (Matrix)malloc(size);
        *matrix = (int)calloc(1, sizeof(int));
        return matrix;
    }

    size = CalculateMatrixSize(row, col);
    matrix = (Matrix)malloc(size);

    for (int i = 0; i < row; i++) {
        matrix[i] = (int*)calloc(col, sizeof(int));
        if (matrix[i] == NULL) {
            FreeMatrix(matrix, row);
            printf("Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
    }

    return matrix;
}

// Function to free the memory allocated for a matrix
void FreeMatrix(Matrix matrix, int row) {
    for (int i = 0; i < row; i++) {
        free(matrix[i]);
    }

    free(matrix);
}

// Function to print the elements of a matrix
void PrintMatrix(Matrix matrix, int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int m, n;

    printf("Enter the number of rows and columns: ");
    scanf("%d %d", &m, &n);

    Matrix A = AllocateMatrix(m, n);

    if (A != NULL) {
        printf("Enter the elements of the matrix:\n");
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                scanf("%d", &A[i][j]);
            }
        }

        printf("The matrix is:\n");
        PrintMatrix(A, m, n);

        FreeMatrix(A, m);
    }

    return 0;
}