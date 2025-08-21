//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

void displayMatrix(int rows, int cols, int matrix[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int r1, int c1, int r2, int c2) {
    if (r1 != r2 || c1 != c2) {
        printf("Matrix addition is not possible. Dimensions do not match!\n");
        return;
    }
    
    int A[r1][c1], B[r2][c2], result[r1][c1];

    printf("Enter elements for Matrix A (%dx%d):\n", r1, c1);
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            scanf("%d", &A[i][j]);
    
    printf("Enter elements for Matrix B (%dx%d):\n", r2, c2);
    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++)
            scanf("%d", &B[i][j]);
    
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            result[i][j] = A[i][j] + B[i][j];

    printf("Result of Matrix Addition:\n");
    displayMatrix(r1, c1, result);
}

void subtractMatrices(int r1, int c1, int r2, int c2) {
    if (r1 != r2 || c1 != c2) {
        printf("Matrix subtraction is not possible. Dimensions do not match!\n");
        return;
    }
    
    int A[r1][c1], B[r2][c2], result[r1][c1];

    printf("Enter elements for Matrix A (%dx%d):\n", r1, c1);
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            scanf("%d", &A[i][j]);
    
    printf("Enter elements for Matrix B (%dx%d):\n", r2, c2);
    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++)
            scanf("%d", &B[i][j]);
    
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            result[i][j] = A[i][j] - B[i][j];

    printf("Result of Matrix Subtraction:\n");
    displayMatrix(r1, c1, result);
}

void multiplyMatrices(int r1, int c1, int r2, int c2) {
    if (c1 != r2) {
        printf("Matrix multiplication is not possible. Column count of the first matrix does not match row count of the second matrix!\n");
        return;
    }

    int A[r1][c1], B[r2][c2], result[r1][c2];

    printf("Enter elements for Matrix A (%dx%d):\n", r1, c1);
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c1; j++)
            scanf("%d", &A[i][j]);
    
    printf("Enter elements for Matrix B (%dx%d):\n", r2, c2);
    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++)
            scanf("%d", &B[i][j]);
    
    // Initialize result matrix to zero
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c2; j++)
            result[i][j] = 0;
    
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c2; j++)
            for (int k = 0; k < c1; k++)
                result[i][j] += A[i][k] * B[k][j];

    printf("Result of Matrix Multiplication:\n");
    displayMatrix(r1, c2, result);
}

int main() {
    int choice;
    int r1, c1, r2, c2;

    while (1) {
        printf("Shape-Shifting Matrix Operations:\n");
        printf("1. Add Matrices\n");
        printf("2. Subtract Matrices\n");
        printf("3. Multiply Matrices\n");
        printf("4. Exit\n");
        printf("Select an operation: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter rows and columns for Matrix A: ");
                scanf("%d %d", &r1, &c1);
                printf("Enter rows and columns for Matrix B: ");
                scanf("%d %d", &r2, &c2);
                addMatrices(r1, c1, r2, c2);
                break;
            case 2:
                printf("Enter rows and columns for Matrix A: ");
                scanf("%d %d", &r1, &c1);
                printf("Enter rows and columns for Matrix B: ");
                scanf("%d %d", &r2, &c2);
                subtractMatrices(r1, c1, r2, c2);
                break;
            case 3:
                printf("Enter rows and columns for Matrix A: ");
                scanf("%d %d", &r1, &c1);
                printf("Enter rows and columns for Matrix B: ");
                scanf("%d %d", &r2, &c2);
                multiplyMatrices(r1, c1, r2, c2);
                break;
            case 4:
                printf("Exiting the shape-shifting realm. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}