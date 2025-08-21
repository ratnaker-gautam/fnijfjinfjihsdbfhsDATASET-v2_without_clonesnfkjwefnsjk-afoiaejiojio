//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MATRIX_SIZE 5
#define MAX_VALUE 100

// Function to generate a random value for the matrix
int random_value() {
    return rand() % MAX_VALUE;
}

// Function to initialize a matrix with random values
void initialize_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] = random_value();
        }
    }
}

// Function to print the matrix formatted like a neon-lit grid
void print_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE], char *title) {
    printf("\n=== %s ===\n", title);
    printf("┌───────┬───────┬───────┬───────┬───────┐\n");
    for (int i = 0; i < MATRIX_SIZE; i++) {
        printf("│ ");
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%3d   │ ", matrix[i][j]);
        }
        printf("\n");
        printf("├───────┼───────┼───────┼───────┼───────┤\n");
    }
    printf("└───────┴───────┴───────┴───────┴───────┘\n");
}

// Function to add two matrices and store the result in a third matrix
void add_matrices(int mat1[MATRIX_SIZE][MATRIX_SIZE], int mat2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = mat1[i][j] + mat2[i][j];
        }
    }
}

// Function to multiply two matrices and store the result in a third matrix
void multiply_matrices(int mat1[MATRIX_SIZE][MATRIX_SIZE], int mat2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = 0; // Initialize to zero
            for (int k = 0; k < MATRIX_SIZE; k++) {
                result[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
}

// Function to simulate a visual 'hack' effect
void visual_hack_effect(int duration) {
    for (int i = 0; i < duration; i++) {
        printf("\r⚡ HACKING .... %d%%", i * 100 / duration);
        fflush(stdout);
        usleep(100000); // Sleep for 100ms
    }
    printf("\n");
}

// The main function where the Agent performs matrix operations
int main() {
    srand(time(NULL));
    
    int matrix1[MATRIX_SIZE][MATRIX_SIZE];
    int matrix2[MATRIX_SIZE][MATRIX_SIZE];
    int sum_matrix[MATRIX_SIZE][MATRIX_SIZE];
    int product_matrix[MATRIX_SIZE][MATRIX_SIZE];

    // Initialize both matrices
    initialize_matrix(matrix1);
    initialize_matrix(matrix2);

    // Print the matrices
    print_matrix(matrix1, "Matrix 1: Cyber Grid");
    print_matrix(matrix2, "Matrix 2: Neon Mirage");

    // Simulate hack effect before performing addition
    visual_hack_effect(10);
    
    // Add the matrices
    add_matrices(matrix1, matrix2, sum_matrix);
    print_matrix(sum_matrix, "Sum Matrix: Ascending Data");

    // Simulate another effect before multiplication
    visual_hack_effect(10);
    
    // Multiply the matrices
    multiply_matrices(matrix1, matrix2, product_matrix);
    print_matrix(product_matrix, "Product Matrix: Synergy");

    // Concluding the operation in a dramatic cyberpunk style
    printf("\nFinalization Complete. All operations performed with stealth and swiftness. Exiting...\n");
    return 0;
}