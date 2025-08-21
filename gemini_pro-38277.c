//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define N 9

// Sudoku puzzle
int grid[N][N];

// Semaphores for each row, column, and box
sem_t row_sems[N], col_sems[N], box_sems[N / 3][N / 3];

// Thread function to solve a cell
void *solve_cell(void *arg) {
    int *cell = (int *)arg;
    int row = cell[0];
    int col = cell[1];

    // Get the box number
    int box_row = row / 3;
    int box_col = col / 3;

    // Wait for the row, column, and box semaphores
    sem_wait(&row_sems[row]);
    sem_wait(&col_sems[col]);
    sem_wait(&box_sems[box_row][box_col]);

    // Find the next available number for the cell
    int num;
    for (num = 1; num <= N; num++) {
        if (is_valid(row, col, num)) {
            grid[row][col] = num;
            break;
        }
    }

    // Release the row, column, and box semaphores
    sem_post(&row_sems[row]);
    sem_post(&col_sems[col]);
    sem_post(&box_sems[box_row][box_col]);

    return NULL;
}

// Check if a number is valid for a cell
int is_valid(int row, int col, int num) {
    // Check row and column
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return 0;
        }
    }

    // Check box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[box_row * 3 + i][box_col * 3 + j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Solve the Sudoku puzzle
int solve() {
    // Initialize semaphores
    for (int i = 0; i < N; i++) {
        sem_init(&row_sems[i], 0, 1);
        sem_init(&col_sems[i], 0, 1);
    }
    for (int i = 0; i < N / 3; i++) {
        for (int j = 0; j < N / 3; j++) {
            sem_init(&box_sems[i][j], 0, 1);
        }
    }

    // Create threads to solve each cell
    pthread_t threads[N * N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int *cell = malloc(2 * sizeof(int));
            cell[0] = i;
            cell[1] = j;
            pthread_create(&threads[i * N + j], NULL, solve_cell, cell);
        }
    }

    // Join all threads
    for (int i = 0; i < N * N; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy semaphores
    for (int i = 0; i < N; i++) {
        sem_destroy(&row_sems[i]);
        sem_destroy(&col_sems[i]);
    }
    for (int i = 0; i < N / 3; i++) {
        for (int j = 0; j < N / 3; j++) {
            sem_destroy(&box_sems[i][j]);
        }
    }

    return 1;
}

// Print the Sudoku puzzle
void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the Sudoku puzzle
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // Solve the Sudoku puzzle
    if (solve()) {
        print_grid();
    } else {
        printf("No solution found.\n");
    }

    return 0;
}