//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to add two matrices
int addMatrices(int A[5][5], int B[5][5], int C[5][5]) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
    return 0;
}

// Function to multiply two matrices
int multiplyMatrices(int A[5][5], int B[5][5], int C[5][5]) {
    int i, j, k;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            C[i][j] = 0;
            for (k = 0; k < 5; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return 0;
}

int main() {
    int A[5][5] = {
        {1, 2, 3, 4, 5},
        {6, 7, 8, 9, 10},
        {11, 12, 13, 14, 15},
        {16, 17, 18, 19, 20},
        {21, 22, 23, 24, 25}
    };
    int B[5][5] = {
        {26, 27, 28, 29, 30},
        {31, 32, 33, 34, 35},
        {36, 37, 38, 39, 40},
        {41, 42, 43, 44, 45},
        {46, 47, 48, 49, 50}
    };
    int C[5][5] = {0};

    // Add two matrices
    addMatrices(A, B, C);

    // Multiply two matrices
    multiplyMatrices(A, B, C);

    // Print the result matrix
    printf("Result Matrix:\n");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    return 0;
}