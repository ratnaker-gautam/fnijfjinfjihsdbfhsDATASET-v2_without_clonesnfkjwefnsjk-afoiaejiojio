//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print the matrix elements
void printMatrix(int mat[10][10]) {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

// Function to perform matrix addition
int addMatrix(int mat1[10][10], int mat2[10][10]) {
    int i, j, k;
    int mat3[10][10];
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            mat3[i][j] = 0;
            for (k = 0; k < 10; k++) {
                mat3[i][j] += mat1[i][k] + mat2[k][j];
            }
        }
    }
    return mat3;
}

// Function to perform matrix multiplication
int multiplyMatrix(int mat1[10][10], int mat2[10][10]) {
    int i, j, k;
    int mat3[10][10];
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            mat3[i][j] = 0;
            for (k = 0; k < 10; k++) {
                mat3[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
    return mat3;
}

int main() {
    int mat1[10][10] = {{1, 2, 3, 4, 5, 6, 7, 8, 9},
                         {2, 4, 6, 8, 10, 12, 14, 16, 18},
                         {3, 6, 9, 12, 15, 18, 21, 24, 27},
                         {4, 8, 12, 16, 20, 24, 28, 32, 36},
                         {5, 10, 15, 20, 25, 30, 35, 40, 45},
                         {6, 12, 18, 24, 30, 36, 42, 48, 54},
                         {7, 14, 21, 28, 35, 42, 49, 56, 63},
                         {8, 16, 24, 32, 40, 48, 56, 64, 72},
                         {9, 18, 27, 36, 45, 54, 63, 72, 81}};

    int mat2[10][10] = {{1, 2, 3, 4, 5, 6, 7, 8, 9},
                         {2, 4, 6, 8, 10, 12, 14, 16, 18},
                         {3, 6, 9, 12, 15, 18, 21, 24, 27},
                         {4, 8, 12, 16, 20, 24, 28, 32, 36},
                         {5, 10, 15, 20, 25, 30, 35, 40, 45},
                         {6, 12, 18, 24, 30, 36, 42, 48, 54},
                         {7, 14, 21, 28, 35, 42, 49, 56, 63},
                         {8, 16, 24, 32, 40, 48, 56, 64, 72},
                         {9, 18, 27, 36, 45, 54, 63, 72, 81}};

    // Perform matrix addition
    int mat3 = addMatrix(mat1, mat2);

    // Print the result
    printMatrix(mat3);

    // Perform matrix multiplication
    int mat4 = multiplyMatrix(mat1, mat2);

    // Print the result
    printMatrix(mat4);

    return 0;
}