//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define ROW 3
#define COL 3

void matrixMultiplication(int matrix1[ROW][COL], int matrix2[ROW][COL], int result[ROW][COL]) {
    int i, j, k;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            result[i][j] = 0;
            for(k=0; k<ROW; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

void transpose(int matrix[ROW][COL], int result[COL][ROW]) {
    int i, j;
    for(i=0; i<ROW; i++) {
        for(j=0; j<COL; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

void main() {
    int matrix1[ROW][COL] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int matrix2[ROW][COL] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    int result[ROW][COL];
    int transposeResult[COL][ROW];

    // Matrix multiplication
    matrixMultiplication(matrix1, matrix2, result);
    printf("Result of matrix multiplication:\n");
    for(int i=0; i<ROW; i++) {
        for(int j=0; j<COL; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    // Transpose of matrix
    transpose(matrix1, transposeResult);
    printf("\nTranspose of matrix1:\n");
    for(int i=0; i<COL; i++) {
        for(int j=0; j<ROW; j++) {
            printf("%d ", transposeResult[i][j]);
        }
        printf("\n");
    }

    return 0;
}