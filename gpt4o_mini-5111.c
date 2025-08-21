//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10
#define DEFAULT_VALUE 15

// Function Prototypes
void init_matrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);
void display_matrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);
void add_matrices(int a[MAX_SIZE][MAX_SIZE], int b[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols);
void multiply_matrices(int a[MAX_SIZE][MAX_SIZE], int b[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows_a, int cols_a, int cols_b);
void find_survivor(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols);

int main() {
    srand(time(NULL));
    
    // Survivors' base setup in the ruins
    int rows = 5, cols = 5;
    int matrix1[MAX_SIZE][MAX_SIZE], matrix2[MAX_SIZE][MAX_SIZE], result[MAX_SIZE][MAX_SIZE];

    // Initialize matrices with random scavenged supplies
    init_matrix(matrix1, rows, cols);
    init_matrix(matrix2, rows, cols);

    printf("Scavenger Supply Matrix 1:\n");
    display_matrix(matrix1, rows, cols);

    printf("\nScavenger Supply Matrix 2:\n");
    display_matrix(matrix2, rows, cols);

    // Add the matrices to find total resources
    add_matrices(matrix1, matrix2, result, rows, cols);
    printf("\nTotal Scavenger Supply (Matrix 1 + Matrix 2):\n");
    display_matrix(result, rows, cols);
    
    // Resources in need of multiplication to get another kind of supply
    int rows_a = 5, cols_a = 5, cols_b = 5; // using same number of columns for multiplication
    int supply_matrix[MAX_SIZE][MAX_SIZE];
    
    printf("\nForming new supply chain via multiplication:\n");
    init_matrix(supply_matrix, rows_a, cols_a);
    printf("Supply Matrix (Matrix to Multiply):\n");
    display_matrix(supply_matrix, rows_a, cols_a);
    
    multiply_matrices(matrix1, supply_matrix, result, rows_a, cols_a, cols_b);
    printf("\nAfter Multiplying Scavenger Supply Matrix 1 with Supply Matrix:\n");
    display_matrix(result, rows_a, cols_b);

    // The last survivor among the matrix values to find who remains skilled
    find_survivor(result, rows_a, cols_b);
    
    return 0;
}

// Function to initialize a matrix with random values
void init_matrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % DEFAULT_VALUE; // Random supplies between 0 and 15
        }
    }
}

// Function to display a given matrix
void display_matrix(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void add_matrices(int a[MAX_SIZE][MAX_SIZE], int b[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

// Function to multiply two matrices
void multiply_matrices(int a[MAX_SIZE][MAX_SIZE], int b[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE], int rows_a, int cols_a, int cols_b) {
    for (int i = 0; i < rows_a; i++) {
        for (int j = 0; j < cols_b; j++) {
            result[i][j] = 0; // Initialize before summing
            for (int k = 0; k < cols_a; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Function to find the maximum value indicating the strongest survivor
void find_survivor(int matrix[MAX_SIZE][MAX_SIZE], int rows, int cols) {
    int max_value = 0;
    int survivor_x = 0, survivor_y = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] > max_value) {
                max_value = matrix[i][j];
                survivor_x = i;
                survivor_y = j;
            }
        }
    }
    printf("\nThe skilled survivor is at (%d, %d) with a supply value of: %d\n", survivor_x, survivor_y, max_value);
}