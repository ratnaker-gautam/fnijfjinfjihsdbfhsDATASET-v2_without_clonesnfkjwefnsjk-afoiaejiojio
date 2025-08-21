//GEMINI-pro DATASET v1.0 Category: Educational ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of rows and columns in the matrix
#define MAX_ROWS 10
#define MAX_COLS 10

// Define the minimum and maximum values for the matrix elements
#define MIN_VALUE -10
#define MAX_VALUE 10

// Define the number of generations for the cellular automaton
#define NUM_GENERATIONS 10

// Create a 2D array to represent the matrix
int matrix[MAX_ROWS][MAX_COLS];

// Function to initialize the matrix with random values
void initialize_matrix() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            matrix[i][j] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        }
    }
}

// Function to print the matrix
void print_matrix() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to update the matrix according to the cellular automaton rules
void update_matrix() {
    // Create a temporary matrix to store the updated values
    int temp_matrix[MAX_ROWS][MAX_COLS];

    // Iterate over each cell in the matrix
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            // Count the number of living neighbors
            int num_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    // Check if the neighbor is within the matrix bounds
                    if (i + k >= 0 && i + k < MAX_ROWS && j + l >= 0 && j + l < MAX_COLS) {
                        // Check if the neighbor is alive
                        if (matrix[i + k][j + l] > 0) {
                            num_neighbors++;
                        }
                    }
                }
            }

            // Update the cell value according to the rules
            if (matrix[i][j] > 0) {
                if (num_neighbors < 2 || num_neighbors > 3) {
                    temp_matrix[i][j] = 0; // Cell dies
                } else {
                    temp_matrix[i][j] = matrix[i][j]; // Cell lives
                }
            } else {
                if (num_neighbors == 3) {
                    temp_matrix[i][j] = 1; // Cell is born
                } else {
                    temp_matrix[i][j] = 0; // Cell remains dead
                }
            }
        }
    }

    // Copy the updated values back to the original matrix
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            matrix[i][j] = temp_matrix[i][j];
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the matrix with random values
    initialize_matrix();

    // Print the initial matrix
    printf("Initial matrix:\n");
    print_matrix();

    // Update the matrix for the specified number of generations
    for (int i = 0; i < NUM_GENERATIONS; i++) {
        update_matrix();
    }

    // Print the final matrix
    printf("\nFinal matrix:\n");
    print_matrix();

    return 0;
}