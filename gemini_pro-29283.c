//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Sudoku grid size
#define N 9

// Number of threads
#define NUM_THREADS 9

// Sudoku grid
int grid[N][N];

// Thread arguments
typedef struct {
    int row;
    int col;
} thread_args;

// Function to check if a number is valid in a given cell
int is_valid(int row, int col, int num) {
    // Check row
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < N; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }

    // Check 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve a Sudoku puzzle
void* solve_sudoku(void* args) {
    // Get thread arguments
    thread_args* arg = (thread_args*)args;
    int row = arg->row;
    int col = arg->col;

    // Try all possible numbers for the current cell
    for (int num = 1; num <= N; num++) {
        if (is_valid(row, col, num)) {
            // Set the number in the grid
            grid[row][col] = num;

            // Check if the puzzle is solved
            if (row == N - 1 && col == N - 1) {
                // Print the solved Sudoku puzzle
                for (int i = 0; i < N; i++) {
                    for (int j = 0; j < N; j++) {
                        printf("%d ", grid[i][j]);
                    }
                    printf("\n");
                }

                // Exit the program
                exit(0);
            }

            // Recursively solve the rest of the puzzle
            if (col == N - 1) {
                solve_sudoku(args);
            } else {
                thread_args next_args;
                next_args.row = row;
                next_args.col = col + 1;
                pthread_t next_thread;
                pthread_create(&next_thread, NULL, solve_sudoku, &next_args);
                pthread_join(next_thread, NULL);
            }

            // Reset the number in the grid
            grid[row][col] = 0;
        }
    }

    // Free the thread arguments
    free(arg);

    return NULL;
}

int main() {
    // Initialize the Sudoku grid with random numbers
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % N + 1;
        }
    }

    // Create threads to solve the Sudoku puzzle
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_args* args = (thread_args*)malloc(sizeof(thread_args));
        args->row = i / N;
        args->col = i % N;
        pthread_create(&threads[i], NULL, solve_sudoku, args);
    }

    // Join all threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}