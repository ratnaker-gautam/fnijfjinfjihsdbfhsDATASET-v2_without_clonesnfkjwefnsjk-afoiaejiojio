//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: artistic
// Artistic Matrix Operations Program
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a 2D array for the matrix
int matrix[5][5];

// Function to print the matrix
void print_matrix(int matrix[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to rotate the matrix by 90 degrees
void rotate_matrix(int matrix[5][5]) {
    // Store the original matrix
    int original[5][5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            original[i][j] = matrix[i][j];
        }
    }

    // Rotate the matrix
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            matrix[i][j] = original[4 - j][i];
        }
    }
}

// Function to flip the matrix horizontally
void flip_matrix_horizontally(int matrix[5][5]) {
    // Store the original matrix
    int original[5][5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            original[i][j] = matrix[i][j];
        }
    }

    // Flip the matrix horizontally
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            matrix[i][j] = original[i][4 - j];
        }
    }
}

// Function to flip the matrix vertically
void flip_matrix_vertically(int matrix[5][5]) {
    // Store the original matrix
    int original[5][5];
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            original[i][j] = matrix[i][j];
        }
    }

    // Flip the matrix vertically
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            matrix[i][j] = original[4 - i][j];
        }
    }
}

// Main function
int main() {
    // Initialize the matrix with random values
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            matrix[i][j] = rand() % 10;
        }
    }

    // Print the matrix
    print_matrix(matrix);

    // Rotate the matrix by 90 degrees
    rotate_matrix(matrix);
    print_matrix(matrix);

    // Flip the matrix horizontally
    flip_matrix_horizontally(matrix);
    print_matrix(matrix);

    // Flip the matrix vertically
    flip_matrix_vertically(matrix);
    print_matrix(matrix);

    return 0;
}