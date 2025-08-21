//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Create two 3x3 matrices
    int matrix1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int matrix2[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
    
    // Transpose the matrices
    int transpose1[3][3];
    int transpose2[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            transpose1[j][i] = matrix1[i][j];
            transpose2[j][i] = matrix2[i][j];
        }
    }
    
    // Add the matrices
    int sum1[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int sum2[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            sum1[i][j] = matrix1[i][j] + transpose1[j][i];
            sum2[i][j] = matrix2[i][j] + transpose2[j][i];
        }
    }
    
    // Print the results
    printf("Matrix 1:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix1[i][j]);
        }
        printf("\n");
    }
    printf("Transpose of Matrix 1:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", transpose1[j][i]);
        }
        printf("\n");
    }
    printf("Matrix 2:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix2[i][j]);
        }
        printf("\n");
    }
    printf("Transpose of Matrix 2:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", transpose2[j][i]);
        }
        printf("\n");
    }
    printf("Sum of Matrix 1 and Transpose of Matrix 1:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", sum1[i][j]);
        }
        printf("\n");
    }
    printf("Sum of Matrix 2 and Transpose of Matrix 2:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", sum2[i][j]);
        }
        printf("\n");
    }
    
    return 0;
}