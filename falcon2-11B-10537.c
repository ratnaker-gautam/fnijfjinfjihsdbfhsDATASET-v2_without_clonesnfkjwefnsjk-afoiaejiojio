//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ROWS 10
#define COLS 10
#define RANGE_X 10
#define RANGE_Y 10
#define SEED 1

// Function to initialize the percolation matrix
void initialize_percolation_matrix(int matrix[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = 0;
        }
    }
}

// Function to check if a cell is reachable from the boundary
int is_reachable(int matrix[ROWS][COLS], int x, int y) {
    // Check if the cell is at the boundary
    if (x == 0 || y == 0 || x == RANGE_X - 1 || y == RANGE_Y - 1) {
        return 1;
    }

    // Check if the cell is reachable from the boundary
    for (int i = 0; i < RANGE_X; i++) {
        for (int j = 0; j < RANGE_Y; j++) {
            if (matrix[x + i][y + j] == 1) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to check if the percolation process has occurred
int has_percolation(int matrix[ROWS][COLS]) {
    int count = 0;

    // Iterate through each cell
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Check if the cell is reachable from the boundary
            if (is_reachable(matrix, i, j)) {
                // Check if the cell is connected to a cell in the opposite diagonal
                if (matrix[i][j] == 1 && matrix[i + RANGE_X - 1][j + RANGE_Y - 1] == 1) {
                    count++;
                }
            }
        }
    }

    // If the count of connected cells is greater than or equal to RANGE_X * RANGE_Y / 2, percolation has occurred
    if (count >= (ROWS * COLS) / 2) {
        return 1;
    }
    return 0;
}

// Function to simulate the percolation process
void simulate_percolation(int matrix[ROWS][COLS]) {
    int count = 0;
    int r, c;

    // Simulate the percolation process
    for (int i = 0; i < 1000000; i++) {
        // Generate random cell indices
        r = rand() % ROWS;
        c = rand() % COLS;

        // If the cell is not already connected, connect it to a random adjacent cell
        if (matrix[r][c] == 0) {
            for (int j = 0; j < 8; j++) {
                int x = r + RANGE_X * j % RANGE_X;
                int y = c + RANGE_Y * j % RANGE_Y;
                if (matrix[x][y] == 0) {
                    matrix[x][y] = 1;
                    count++;
                    break;
                }
            }
        }
    }

    // If percolation has occurred, print a success message
    if (has_percolation(matrix)) {
        printf("Percolation occurred!\n");
    } else {
        printf("Percolation did not occur.\n");
    }
}

int main() {
    // Initialize the percolation matrix
    int matrix[ROWS][COLS] = {0};
    initialize_percolation_matrix(matrix);

    // Simulate the percolation process
    simulate_percolation(matrix);

    // Print the final state of the percolation matrix
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}