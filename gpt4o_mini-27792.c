//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define SIZE 9
#define SUBGRID_SIZE 3

int grid[SIZE][SIZE];
pthread_mutex_t mutex;

typedef struct {
    int row;
    int col;
} Position;

bool is_valid(int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num || grid[row - row % SUBGRID_SIZE + x / SUBGRID_SIZE][col - col % SUBGRID_SIZE + x % SUBGRID_SIZE] == num) {
            return false;
        }
    }
    return true;
}

bool solve_sudoku() {
    int row, col, num;

    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                for (num = 1; num <= SIZE; num++) {
                    if (is_valid(row, col, num)) {
                        grid[row][col] = num;

                        if (solve_sudoku()) {
                            return true;
                        }

                        grid[row][col] = 0;
                    }
                }
                return false; // Trigger backtracking
            }
        }
    }
    return true; // Solved
}

void* thread_solve(void* arg) {
    Position* pos = (Position*)arg;
    
    int row = pos->row;
    int col = pos->col;
    
    for (int num = 1; num <= SIZE; num++) {
        if (is_valid(row, col, num)) {
            pthread_mutex_lock(&mutex);
            grid[row][col] = num;
            if (solve_sudoku()) {
                pthread_mutex_unlock(&mutex);
                return NULL; // Found the solution
            }
            grid[row][col] = 0;
            pthread_mutex_unlock(&mutex);
        }
    }
    return NULL; // Trigger backtracking
}

void start_solving_with_threads() {
    pthread_t threads[SIZE * SIZE];
    int thread_count = 0;

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                Position* pos = malloc(sizeof(Position));
                pos->row = row;
                pos->col = col;
                pthread_create(&threads[thread_count++], NULL, thread_solve, (void*)pos);
            }
        }
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

void print_grid() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

int main() {
    pthread_mutex_init(&mutex, NULL);

    // Sample Sudoku puzzle to solve (0 represents empty cells)
    int sample[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    // Copy sample to grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = sample[i][j];
        }
    }

    if (solve_sudoku()) {
        printf("Sudoku solved:\n");
        print_grid();
    } else {
        printf("No solution exists.\n");
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}