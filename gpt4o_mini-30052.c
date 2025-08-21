//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define N 9
#define SUBGRID 3

int sudoku[N][N];

pthread_mutex_t lock;

bool isSafe(int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (sudoku[row][x] == num || sudoku[x][col] == num || 
            sudoku[row - row % SUBGRID + x / SUBGRID][col - col % SUBGRID + x % SUBGRID] == num) {
            return false;
        }
    }
    return true;
}

void printSudoku() {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", sudoku[r][d]);
        }
        printf("\n");
    }
}

typedef struct {
    int row;
    int col;
} Cell;

void* solveSudoku(void* arg) {
    Cell cell = *(Cell*)arg;
    int row = cell.row;
    int col = cell.col;

    if (row == N - 1 && col == N) return NULL;
    if (col == N) {
        row++;
        col = 0;
    }
    if (sudoku[row][col] != 0) {
        Cell next = {row, col + 1};
        return solveSudoku((void*)&next);
    }

    for (int num = 1; num <= N; num++) {
        pthread_mutex_lock(&lock);
        if (isSafe(row, col, num)) {
            sudoku[row][col] = num;

            Cell next = {row, col + 1};
            pthread_t tid;
            pthread_create(&tid, NULL, solveSudoku, (void*)&next);
            pthread_join(tid, NULL);
            if (sudoku[row][col] != 0) {
                pthread_mutex_unlock(&lock);
                return NULL; // found a solution, exiting
            }
            sudoku[row][col] = 0; // backtrack
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main() {
    pthread_mutex_init(&lock, NULL);

    // Example input Sudoku puzzle (0s are empty Cells)
    int exampleSudoku[N][N] = {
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
            sudoku[r][d] = exampleSudoku[r][d];
        }
    }

    Cell startCell = {0, 0};
    pthread_t tid;
    pthread_create(&tid, NULL, solveSudoku, (void*)&startCell);
    pthread_join(tid, NULL);

    printf("Sudoku grid solved:\n");
    printSudoku();

    pthread_mutex_destroy(&lock);
    return 0;
}