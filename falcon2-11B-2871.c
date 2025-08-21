//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

// Function to add two matrices
void addMatrix(int matrix1[3][3], int matrix2[3][3], int matrix3[3][3]) {
    // Iterate over rows and columns
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            // Add corresponding elements of both matrices
            matrix3[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrix(int matrix1[3][3], int matrix2[3][3], int matrix3[3][3]) {
    // Iterate over rows and columns
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            // Multiply corresponding elements of both matrices
            matrix3[i][j] = 0;
            for (int k = 0; k < 3; k++) {
                matrix3[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main() {
    int matrix1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int matrix2[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
    int matrix3[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};

    // Add two matrices
    addMatrix(matrix1, matrix2, matrix3);

    // Multiply two matrices
    multiplyMatrix(matrix1, matrix2, matrix3);

    // Print the resulting matrix
    printf("Resulting matrix:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix3[i][j]);
        }
        printf("\n");
    }

    return 0;
}