//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: multi-threaded
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>

// Sudoku grid size
#define SIZE 9

// Number of threads
#define NUM_THREADS 9

// Sudoku grid
int grid[SIZE][SIZE];

// Thread arguments
typedef struct {
    int row;
    int col;
} thread_args;

// Thread function
void *solve_sudoku(void *args) {
    thread_args *arg = (thread_args *)args;
    int row = arg->row;
    int col = arg->col;

    // Check if the cell is already filled
    if (grid[row][col] != 0) {
        return NULL;
    }

    // Try all possible values for the cell
    for (int value = 1; value <= SIZE; value++) {
        // Check if the value is valid
        if (is_valid(row, col, value)) {
            // Set the cell to the value
            grid[row][col] = value;

            // Recursively solve the rest of the grid
            if (solve_sudoku(arg)) {
                return NULL;
            }

            // If no solution is found, reset the cell to 0
            grid[row][col] = 0;
        }
    }

    return NULL;
}

// Check if a value is valid for a cell
int is_valid(int row, int col, int value) {
    // Check if the value is already present in the row
    for (int i = 0; i < SIZE; i++) {
        if (grid[row][i] == value) {
            return 0;
        }
    }

    // Check if the value is already present in the column
    for (int i = 0; i < SIZE; i++) {
        if (grid[i][col] == value) {
            return 0;
        }
    }

    // Check if the value is already present in the 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (grid[i][j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

// Print the Sudoku grid
void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the Sudoku grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    thread_args args[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        args[i].row = i / 3;
        args[i].col = i % 3;
        pthread_create(&threads[i], NULL, solve_sudoku, &args[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the solved Sudoku grid
    print_grid();

    return 0;
}