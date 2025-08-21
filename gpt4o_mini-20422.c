//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define N 9

int sudoku[N][N];

// Function to check if a number is safe to place in a given cell
bool isSafe(int row, int col, int num) {
    // Check if the number is not in the current row and current column
    for (int x = 0; x < N; x++) {
        if (sudoku[row][x] == num || sudoku[x][col] == num) {
            return false;
        }
    }

    // Check in the 3x3 subgrid
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudoku[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

// Structure to hold arguments for thread function
typedef struct {
    int row;
    int col;
} cell;

// The thread function for solving the Sudoku
void* solveSudoku(void* arg) {
    cell* c = (cell*)arg;
    int row = c->row;
    int col = c->col;
    
    if (row == N - 1 && col == N) {
        pthread_exit(NULL); // Finished solving
    }
    if (col == N) {
        row++; // Move to the next row
        col = 0;
    }
    if (sudoku[row][col] != 0) {
        cell nextCell = { row, col + 1 };
        solveSudoku((void*)&nextCell);
    } else {
        for (int num = 1; num <= 9; num++) {
            if (isSafe(row, col, num)) {
                sudoku[row][col] = num;
                cell nextCell = { row, col + 1 };
                pthread_t tid;
                pthread_create(&tid, NULL, solveSudoku, (void*)&nextCell);
                
                // Wait for the thread to finish
                pthread_join(tid, NULL);

                // Check if a solution has been found
                if (sudoku[row][col] != 0) {
                    return NULL;
                }
                // Backtrack
                sudoku[row][col] = 0;
            }
        }
    }
    pthread_exit(NULL);
}

// Function to print the Sudoku
void printSudoku() {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", sudoku[r][d]);
        }
        printf("\n");
    }
}

// Function to initialize the Sudoku board
void initSudoku() {
    // Example Sudoku puzzle
    int initial[N][N] = {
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

    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            sudoku[r][d] = initial[r][d];
        }
    }
}

int main() {
    initSudoku();
    printf("Original Sudoku:\n");
    printSudoku();

    cell startCell = {0, 0};
    pthread_t tid;
    pthread_create(&tid, NULL, solveSudoku, (void*)&startCell);
    
    // Wait for the solving thread to finish
    pthread_join(tid, NULL);

    printf("Solved Sudoku:\n");
    printSudoku();

    return 0;
}