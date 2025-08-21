//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

void generateRandomMatrix(int matrix[][COLS], int row, int col) {
    srand(time(NULL));
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            matrix[i][j] = rand() % 100;
        }
    }
}

void printMatrix(int matrix[][COLS], int row, int col) {
    for (int i = 0; i < row; i++) {
        for (int j = 0; j < col; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int matrix1[ROWS][COLS], matrix2[ROWS][COLS], result[ROWS][COLS];

    generateRandomMatrix(matrix1, ROWS, COLS);
    generateRandomMatrix(matrix2, ROWS, COLS);

    printf("Matrix 1:\n");
    printMatrix(matrix1, ROWS, COLS);

    printf("Matrix 2:\n");
    printMatrix(matrix2, ROWS, COLS);

    int sum = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
            sum += result[i][j];
        }
    }

    printf("Sum of elements in the resultant matrix: %d\n", sum);

    printf("Resultant Matrix:\n");
    printMatrix(result, ROWS, COLS);

    return 0;
}