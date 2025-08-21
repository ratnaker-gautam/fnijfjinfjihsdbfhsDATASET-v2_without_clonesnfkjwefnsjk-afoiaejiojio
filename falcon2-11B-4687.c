//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define ROWS 3
#define COLS 3

int main() {
    // Create a 3x3 matrix of random integers
    int matrix[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 100;
        }
    }

    // Print the original matrix
    printf("Original Matrix:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Transpose the matrix
    int transposed[COLS][ROWS];
    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            transposed[i][j] = matrix[j][i];
        }
    }

    // Print the transposed matrix
    printf("Transposed Matrix:\n");
    for (int i = 0; i < COLS; i++) {
        for (int j = 0; j < ROWS; j++) {
            printf("%d ", transposed[i][j]);
        }
        printf("\n");
    }

    // Calculate the sum of each row in the original matrix
    int rowSums[ROWS];
    for (int i = 0; i < ROWS; i++) {
        int sum = 0;
        for (int j = 0; j < COLS; j++) {
            sum += matrix[i][j];
        }
        rowSums[i] = sum;
    }

    // Print the row sums
    printf("Row Sums:\n");
    for (int i = 0; i < ROWS; i++) {
        printf("%d ", rowSums[i]);
    }
    printf("\n");

    // Calculate the sum of each column in the original matrix
    int colSums[COLS];
    for (int j = 0; j < COLS; j++) {
        int sum = 0;
        for (int i = 0; i < ROWS; i++) {
            sum += matrix[i][j];
        }
        colSums[j] = sum;
    }

    // Print the column sums
    printf("Column Sums:\n");
    for (int j = 0; j < COLS; j++) {
        printf("%d ", colSums[j]);
    }
    printf("\n");

    return 0;
}