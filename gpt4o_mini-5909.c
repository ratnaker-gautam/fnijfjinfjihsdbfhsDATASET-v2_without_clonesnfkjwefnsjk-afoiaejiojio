//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void displayMatrix(int rows, int cols, int matrix[rows][cols]);
void addMatrices(int rows, int cols, int matrix1[rows][cols], int matrix2[rows][cols], int result[rows][cols]);
void subtractMatrices(int rows, int cols, int matrix1[rows][cols], int matrix2[rows][cols], int result[rows][cols]);
void multiplyMatrices(int rows1, int cols1, int matrix1[rows1][cols1], int rows2, int cols2, int matrix2[rows2][cols2], int result[rows1][cols2]);

int main() {
    int rows1, cols1, rows2, cols2;

    // Input dimensions of the first matrix
    printf("Enter the number of rows of the first matrix: ");
    scanf("%d", &rows1);
    printf("Enter the number of columns of the first matrix: ");
    scanf("%d", &cols1);

    // Allocate memory for the first matrix
    int matrix1[rows1][cols1];
    printf("Enter elements of the first matrix:\n");
    for(int i = 0; i < rows1; i++) {
        for(int j = 0; j < cols1; j++) {
            scanf("%d", &matrix1[i][j]);
        }
    }

    // Input dimensions of the second matrix
    printf("Enter the number of rows of the second matrix: ");
    scanf("%d", &rows2);
    printf("Enter the number of columns of the second matrix: ");
    scanf("%d", &cols2);

    if (rows1 != rows2 || cols1 != cols2) {
        printf("Matrices must be of the same dimensions for addition and subtraction.\n");
        return 0;
    }

    // Allocate memory for the second matrix
    int matrix2[rows2][cols2];
    printf("Enter elements of the second matrix:\n");
    for(int i = 0; i < rows2; i++) {
        for(int j = 0; j < cols2; j++) {
            scanf("%d", &matrix2[i][j]);
        }
    }

    // Addition
    int sum[rows1][cols1];
    addMatrices(rows1, cols1, matrix1, matrix2, sum);
    printf("Result of Addition:\n");
    displayMatrix(rows1, cols1, sum);

    // Subtraction
    int difference[rows1][cols1];
    subtractMatrices(rows1, cols1, matrix1, matrix2, difference);
    printf("Result of Subtraction:\n");
    displayMatrix(rows1, cols1, difference);

    // For multiplication, ensure matrices are compatible
    printf("Enter the number of columns of the second matrix for multiplication: ");
    int newCols2;
    scanf("%d", &newCols2);
    if (cols1 != rows2) {
        printf("Matrices cannot be multiplied. The number of columns in the first "
               "must equal the number of rows in the second matrix.\n");
        return 0;
    }

    int matrix2ForMultiplication[rows2][newCols2];
    printf("Enter elements of the second matrix for multiplication:\n");
    for(int i = 0; i < rows2; i++) {
        for(int j = 0; j < newCols2; j++) {
            scanf("%d", &matrix2ForMultiplication[i][j]);
        }
    }

    // Multiplication
    int product[rows1][newCols2];
    multiplyMatrices(rows1, cols1, matrix1, rows2, newCols2, matrix2ForMultiplication, product);
    printf("Result of Multiplication:\n");
    displayMatrix(rows1, newCols2, product);

    return 0;
}

void displayMatrix(int rows, int cols, int matrix[rows][cols]) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int rows, int cols, int matrix1[rows][cols], int matrix2[rows][cols], int result[rows][cols]) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void subtractMatrices(int rows, int cols, int matrix1[rows][cols], int matrix2[rows][cols], int result[rows][cols]) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

void multiplyMatrices(int rows1, int cols1, int matrix1[rows1][cols1], int rows2, int cols2, int matrix2[rows2][cols2], int result[rows1][cols2]) {
    for(int i = 0; i < rows1; i++) {
        for(int j = 0; j < cols2; j++) {
            result[i][j] = 0;
            for(int k = 0; k < cols1; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}