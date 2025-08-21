//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void fillMatrix(int arr[][100], int rows, int cols);
void printMatrix(int arr[][100], int rows, int cols);
int sumDiagonal(int arr[][100], int size);
void transposeMatrix(int arr[][100], int transposed[][100], int rows, int cols);
void multiplyMatrices(int m1[][100], int m2[][100], int res[][100], int r1, int c1, int c2);
void generateRandomMatrix(int arr[][100], int rows, int cols);

int main() {
    srand(time(0)); // Seed for random number generation

    int rows, cols, choice;

    printf("Welcome to the Surprising Math Matrix Program!\n");
    
    printf("Enter the number of rows for your matrix (max 100): ");
    scanf("%d", &rows);
    printf("Enter the number of columns for your matrix (max 100): ");
    scanf("%d", &cols);
    
    // Create a matrix
    int matrix[100][100];
    generateRandomMatrix(matrix, rows, cols);
    
    printf("\nHere's your random matrix:\n");
    printMatrix(matrix, rows, cols);
    
    printf("\nChoose an operation to perform:\n");
    printf("1. Sum of Diagonal (for square matrix)\n");
    printf("2. Transpose of the matrix\n");
    printf("3. Multiply by another matrix\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    while (choice != 4) {
        switch(choice) {
            case 1:
                if (rows == cols) {
                    int diagonalSum = sumDiagonal(matrix, rows);
                    printf("The sum of the diagonal elements is: %d\n", diagonalSum);
                } else {
                    printf("Cannot compute diagonal sum for non-square matrices!\n");
                }
                break;

            case 2: {
                int transposed[100][100];
                transposeMatrix(matrix, transposed, rows, cols);
                printf("\nThe transposed matrix is:\n");
                printMatrix(transposed, cols, rows);
                break;
            }

            case 3: {
                int r2, c2;

                printf("Enter the number of rows for the second matrix: ");
                scanf("%d", &r2);
                printf("Enter the number of columns for the second matrix: ");
                scanf("%d", &c2);
                
                if (cols != r2) {
                    printf("Matrix multiplication is not possible with these dimensions!\n");
                } else {
                    int secondMatrix[100][100], result[100][100] = {0};
                    generateRandomMatrix(secondMatrix, r2, c2);
                    
                    printf("\nHere's your second random matrix:\n");
                    printMatrix(secondMatrix, r2, c2);
                    
                    multiplyMatrices(matrix, secondMatrix, result, rows, cols, c2);
                    printf("\nThe result of multiplication is:\n");
                    printMatrix(result, rows, c2);
                }
                break;
            }

            default:
                printf("Invalid choice! Please try again.\n");
        }

        printf("\nChoose an operation to perform:\n");
        printf("1. Sum of Diagonal (for square matrix)\n");
        printf("2. Transpose of the matrix\n");
        printf("3. Multiply by another matrix\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
    }
    
    printf("Thank you for using the Surprising Math Matrix Program! Goodbye!\n");
    return 0;
}

void fillMatrix(int arr[][100], int rows, int cols) {
    // This will simply fill the matrix with incremental values
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            arr[i][j] = i + j;
}

void printMatrix(int arr[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%4d ", arr[i][j]);
        printf("\n");
    }
}

int sumDiagonal(int arr[][100], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++)
        sum += arr[i][i];
    return sum;
}

void transposeMatrix(int arr[][100], int transposed[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            transposed[j][i] = arr[i][j];
}

void multiplyMatrices(int m1[][100], int m2[][100], int res[][100], int r1, int c1, int c2) {
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c2; j++)
            for (int k = 0; k < c1; k++)
                res[i][j] += m1[i][k] * m2[k][j];
}

void generateRandomMatrix(int arr[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            arr[i][j] = rand() % 10; // Random values between 0 and 9
}