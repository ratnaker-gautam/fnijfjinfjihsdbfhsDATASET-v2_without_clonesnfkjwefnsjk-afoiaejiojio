//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

int main() {
    int matrix[MAX_SIZE][MAX_SIZE];
    int row, col, value;

    // Initialize matrix
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < MAX_SIZE; col++) {
            matrix[row][col] = 0;
        }
    }

    // Set some values
    matrix[1][2] = 10;
    matrix[2][3] = 20;
    matrix[3][4] = 30;
    matrix[4][5] = 40;
    matrix[5][6] = 50;

    // Print matrix
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < MAX_SIZE; col++) {
            printf("%d ", matrix[row][col]);
        }
        printf("\n");
    }

    // Transpose matrix
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < row; col++) {
            value = matrix[row][col];
            matrix[row][col] = matrix[col][row];
            matrix[col][row] = value;
        }
    }

    // Print transposed matrix
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < MAX_SIZE; col++) {
            printf("%d ", matrix[row][col]);
        }
        printf("\n");
    }

    return 0;
}