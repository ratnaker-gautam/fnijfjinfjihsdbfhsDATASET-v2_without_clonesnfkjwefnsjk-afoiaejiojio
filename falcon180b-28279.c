//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int main() {
    int matrix[ROWS][COLS];
    int i, j;

    // Initialize matrix with random values
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 100;
        }
    }

    // Print matrix
    printf("Matrix:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Calculate sum of matrix elements
    int sum = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            sum += matrix[i][j];
        }
    }
    printf("\nSum of matrix elements: %d\n", sum);

    // Calculate average of matrix elements
    double avg = (double) sum / (ROWS * COLS);
    printf("Average of matrix elements: %.2f\n", avg);

    // Calculate standard deviation of matrix elements
    double std_dev = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            std_dev += pow((matrix[i][j] - avg), 2);
        }
    }
    std_dev = sqrt(std_dev / (ROWS * COLS));
    printf("Standard deviation of matrix elements: %.2f\n", std_dev);

    // Calculate maximum and minimum values in matrix
    int max_val = matrix[0][0];
    int min_val = matrix[0][0];
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (matrix[i][j] > max_val) {
                max_val = matrix[i][j];
            }
            if (matrix[i][j] < min_val) {
                min_val = matrix[i][j];
            }
        }
    }
    printf("Maximum value in matrix: %d\n", max_val);
    printf("Minimum value in matrix: %d\n", min_val);

    return 0;
}