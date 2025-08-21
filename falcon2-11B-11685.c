//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: thoughtful
#include<stdio.h>

// Define a function to perform matrix addition
void addMatrix(int A[100][100], int B[100][100], int C[100][100]) {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

// Define a function to perform matrix multiplication
void multiplyMatrix(int A[100][100], int B[100][100], int C[100][100]) {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            for (int k = 0; k < 100; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main() {
    int A[100][100] = {{1, 2, 3, 4, 5},
                        {6, 7, 8, 9, 10},
                        {11, 12, 13, 14, 15},
                        {16, 17, 18, 19, 20},
                        {21, 22, 23, 24, 25}};
    int B[100][100] = {{2, 3, 4, 5, 6},
                        {7, 8, 9, 10, 11},
                        {12, 13, 14, 15, 16},
                        {17, 18, 19, 20, 21},
                        {22, 23, 24, 25, 26}};
    int C[100][100] = {{0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0}};

    // Perform matrix addition
    addMatrix(A, B, C);

    // Perform matrix multiplication
    multiplyMatrix(A, B, C);

    printf("Resultant Matrix: \n");
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    return 0;
}