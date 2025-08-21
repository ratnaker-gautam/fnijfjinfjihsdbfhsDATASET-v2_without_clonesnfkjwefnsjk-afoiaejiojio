//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Sudoku board
int board[9][9];

// Thread arguments
typedef struct {
    int row;
    int col;
} thread_args;

// Thread function
void *solve_cell(void *args) {
    thread_args *arg = (thread_args *)args;
    int row = arg->row;
    int col = arg->col;

    // Check for valid values
    for (int i = 0; i < 9; i++) {
        if (board[row][i] != 0 || board[i][col] != 0) {
            continue;
        }

        // Check if the value is valid in the 3x3 box
        int box_row = row / 3 * 3;
        int box_col = col / 3 * 3;
        for (int j = box_row; j < box_row + 3; j++) {
            for (int k = box_col; k < box_col + 3; k++) {
                if (board[j][k] == i + 1) {
                    return NULL;
                }
            }
        }

        // Assign the value to the cell
        board[row][col] = i + 1;

        // Recursively solve the rest of the board
        pthread_t threads[8];
        thread_args next_args[8];

        // Create threads for the remaining cells in the row and column
        for (int i = 0; i < 9; i++) {
            if (i == col) {
                continue;
            }
            next_args[i].row = row;
            next_args[i].col = i;
            pthread_create(&threads[i], NULL, solve_cell, &next_args[i]);
        }
        for (int i = 0; i < 9; i++) {
            if (i == row) {
                continue;
            }
            next_args[i].row = i;
            next_args[i].col = col;
            pthread_create(&threads[i], NULL, solve_cell, &next_args[i]);
        }

        // Wait for all threads to finish
        for (int i = 0; i < 9; i++) {
            pthread_join(threads[i], NULL);
        }

        // Check if the board is solved
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (board[i][j] == 0) {
                    return NULL;
                }
            }
        }

        // The board is solved, return success
        return (void *)1;
    }

    // No valid value found, return failure
    return NULL;
}

int main() {
    // Initialize the board
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = 0;
        }
    }

    // Read the board from the user
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            scanf("%d", &board[i][j]);
        }
    }

    // Create a thread for each cell
    pthread_t threads[81];
    thread_args args[81];
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            args[i * 9 + j].row = i;
            args[i * 9 + j].col = j;
            pthread_create(&threads[i * 9 + j], NULL, solve_cell, &args[i * 9 + j]);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < 81; i++) {
        pthread_join(threads[i], NULL);
    }

    // Check if the board is solved
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                printf("No solution found.\n");
                return 1;
            }
        }
    }

    // Print the solved board
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}