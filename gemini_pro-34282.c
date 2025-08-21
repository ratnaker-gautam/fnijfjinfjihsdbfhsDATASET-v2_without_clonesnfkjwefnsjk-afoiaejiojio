//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 9

// Sudoku board
int board[N][N];

// Thread arguments
struct thread_args {
    int row;
    int col;
};

// Thread function
void *solve_sudoku(void *args) {
    // Get the thread arguments
    struct thread_args *arg = (struct thread_args *)args;
    int row = arg->row;
    int col = arg->col;

    // Try all possible values for the cell
    for (int i = 1; i <= N; i++) {
        // Check if the value is valid
        if (is_valid(board, row, col, i)) {
            // Set the cell to the value
            board[row][col] = i;

            // Recursively call the function to solve the rest of the board
            if (solve_sudoku(args)) {
                return (void *)1;
            }

            // If the recursive call fails, reset the cell to 0
            board[row][col] = 0;
        }
    }

    // If no valid value was found, return NULL
    return NULL;
}

// Function to check if a value is valid for a cell
int is_valid(int board[N][N], int row, int col, int value) {
    // Check if the value is already in the row
    for (int i = 0; i < N; i++) {
        if (board[row][i] == value) {
            return 0;
        }
    }

    // Check if the value is already in the column
    for (int i = 0; i < N; i++) {
        if (board[i][col] == value) {
            return 0;
        }
    }

    // Check if the value is already in the 3x3 subgrid
    int row_start = (row / 3) * 3;
    int col_start = (col / 3) * 3;
    for (int i = row_start; i < row_start + 3; i++) {
        for (int j = col_start; j < col_start + 3; j++) {
            if (board[i][j] == value) {
                return 0;
            }
        }
    }

    // If the value is not already in the row, column, or subgrid, it is valid
    return 1;
}

// Function to print the Sudoku board
void print_board(int board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the Sudoku board
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }

    // Create a thread pool
    pthread_t threads[N * N];

    // Create and start a thread for each cell
    int thread_count = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            struct thread_args *args = malloc(sizeof(struct thread_args));
            args->row = i;
            args->col = j;
            pthread_create(&threads[thread_count], NULL, solve_sudoku, (void *)args);
            thread_count++;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the solved Sudoku board
    print_board(board);

    return 0;
}