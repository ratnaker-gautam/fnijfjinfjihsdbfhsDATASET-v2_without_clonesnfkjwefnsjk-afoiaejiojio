//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 4

int main() {
    int i, j;
    int matrix1[ROWS][COLS] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}};
    int matrix2[ROWS][COLS] = {{13, 14, 15, 16}, {17, 18, 19, 20}, {21, 22, 23, 24}};
    int sum_matrix[ROWS][COLS];

    // Matrix addition
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            sum_matrix[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }

    // Display sum matrix
    printf("\nSum Matrix:\n");
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            printf("%d ", sum_matrix[i][j]);
        }
        printf("\n");
    }

    // Matrix subtraction
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            sum_matrix[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }

    // Display difference matrix
    printf("\nDifference Matrix:\n");
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            printf("%d ", sum_matrix[i][j]);
        }
        printf("\n");
    }

    // Matrix multiplication
    int result_matrix[ROWS][COLS];
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            result_matrix[i][j] = 0;
            for(int k=0; k<ROWS; k++) {
                result_matrix[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }

    // Display result matrix
    printf("\nResult Matrix:\n");
    for(i=0; i<ROWS; i++) {
        for(j=0; j<COLS; j++) {
            printf("%d ", result_matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}