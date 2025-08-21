//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define SIZE 9
#define SUBGRID_SIZE 3

int grid[SIZE][SIZE];
pthread_mutex_t lock;

typedef struct {
    int row;
    int col;
} Cell;

bool isSafe(int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }
    
    int startRow = row - row % SUBGRID_SIZE;
    int startCol = col - col % SUBGRID_SIZE;
    for (int i = 0; i < SUBGRID_SIZE; i++) {
        for (int j = 0; j < SUBGRID_SIZE; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    
    return true;
}

bool solveSudoku() {
    int row, col;
    bool empty = true;
    
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                empty = false;
                break;
            }
        }
        if (!empty) {
            break;
        }
    }
    
    if (empty) {
        return true; // Puzzle solved
    }

    for (int num = 1; num <= SIZE; num++) {
        pthread_mutex_lock(&lock);
        if (isSafe(row, col, num)) {
            grid[row][col] = num;
            if (solveSudoku()) {
                pthread_mutex_unlock(&lock);
                return true;
            }
            grid[row][col] = 0; // Undo
        }
        pthread_mutex_unlock(&lock);
    }
    
    return false;
}

void printGrid() {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

void *threadSolveSudoku(void *arg) {
    if (solveSudoku()) {
        printf("Solution found:\n");
        printGrid();
    } else {
        printf("No solution exists.\n");
    }
    return NULL;
}

int main() {
    pthread_t thread;
    pthread_mutex_init(&lock, NULL);

    // Sample Sudoku Puzzle (0 means empty)
    int samplePuzzle[SIZE][SIZE] = {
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

    // Copy the sample puzzle to the global grid
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            grid[r][d] = samplePuzzle[r][d];
        }
    }

    // Create a thread to solve the Sudoku
    pthread_create(&thread, NULL, threadSolveSudoku, NULL);
    pthread_join(thread, NULL);
    
    pthread_mutex_destroy(&lock);
    return 0;
}