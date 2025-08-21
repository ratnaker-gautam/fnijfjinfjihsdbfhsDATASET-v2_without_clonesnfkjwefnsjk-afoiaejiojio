//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rows and columns in the matrix
#define ROWS 5
#define COLUMNS 5

// Define the maximum value for the matrix elements
#define MAX_VALUE 100

// Generate a random matrix
void generate_matrix(int matrix[ROWS][COLUMNS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            matrix[i][j] = rand() % MAX_VALUE;
        }
    }
}

// Print the matrix to the console
void print_matrix(int matrix[ROWS][COLUMNS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Find the maximum value in the matrix
int find_max(int matrix[ROWS][COLUMNS]) {
    int max = matrix[0][0];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (matrix[i][j] > max) {
                max = matrix[i][j];
            }
        }
    }
    return max;
}

// Find the minimum value in the matrix
int find_min(int matrix[ROWS][COLUMNS]) {
    int min = matrix[0][0];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (matrix[i][j] < min) {
                min = matrix[i][j];
            }
        }
    }
    return min;
}

// Find the sum of all the elements in the matrix
int find_sum(int matrix[ROWS][COLUMNS]) {
    int sum = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            sum += matrix[i][j];
        }
    }
    return sum;
}

// Find the average of all the elements in the matrix
double find_average(int matrix[ROWS][COLUMNS]) {
    int sum = find_sum(matrix);
    double average = (double)sum / (ROWS * COLUMNS);
    return average;
}

// Print the statistics of the matrix to the console
void print_stats(int matrix[ROWS][COLUMNS]) {
    int max = find_max(matrix);
    int min = find_min(matrix);
    int sum = find_sum(matrix);
    double average = find_average(matrix);
    printf("The maximum value in the matrix is: %d\n", max);
    printf("The minimum value in the matrix is: %d\n", min);
    printf("The sum of all the elements in the matrix is: %d\n", sum);
    printf("The average of all the elements in the matrix is: %f\n", average);
}

int main() {
    // Declare the matrix
    int matrix[ROWS][COLUMNS];

    // Generate a random matrix
    generate_matrix(matrix);

    // Print the matrix to the console
    printf("The randomly generated matrix is:\n");
    print_matrix(matrix);

    // Print the statistics of the matrix to the console
    printf("\nThe statistics of the matrix are:\n");
    print_stats(matrix);

    return 0;
}