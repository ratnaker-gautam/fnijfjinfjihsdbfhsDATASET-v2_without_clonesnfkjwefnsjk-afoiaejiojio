//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define SIZE 9
#define SUBGRID_SIZE 3

typedef struct {
    int grid[SIZE][SIZE];
    int row;
    int col;
} SudokuTask;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
bool solved = false;

void print_grid(int grid[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

bool is_valid(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++)
        if (grid[row][x] == num || grid[x][col] == num)
            return false;

    int startRow = row - row % SUBGRID_SIZE, startCol = col - col % SUBGRID_SIZE;
    for (int r = 0; r < SUBGRID_SIZE; r++)
        for (int d = 0; d < SUBGRID_SIZE; d++)
            if (grid[r + startRow][d + startCol] == num)
                return false;

    return true;
}

void* solve_sudoku(void* arg) {
    SudokuTask* task = (SudokuTask*)arg;

    if (solved) {
        pthread_exit(NULL);
    }

    int row = task->row;
    int col = task->col;

    if (row == SIZE - 1 && col == SIZE)
        solved = true;

    if (col == SIZE) {
        row++;
        col = 0;
    }

    if (task->grid[row][col] != 0)
        pthread_exit(NULL); // Skip if cell is already filled

    for (int num = 1; num <= SIZE; num++) {
        if (is_valid(task->grid, row, col, num)) {
            pthread_mutex_lock(&mutex);
            task->grid[row][col] = num;

            SudokuTask new_task = {.grid = {0}}; 
            memcpy(new_task.grid, task->grid, sizeof(new_task.grid));
            new_task.row = row;
            new_task.col = col + 1;

            // Create a new thread for the next cell
            pthread_t tid;
            pthread_create(&tid, NULL, solve_sudoku, (void*)&new_task);
            pthread_join(tid, NULL);

            if (solved) {
                pthread_mutex_unlock(&mutex);
                pthread_exit(NULL);
            }

            task->grid[row][col] = 0; // Backtrack
            pthread_mutex_unlock(&mutex);
        }
    }

    pthread_exit(NULL);
}

void solve(int grid[SIZE][SIZE]) {
    SudokuTask initial_task = {.grid = {0}, .row = 0, .col = 0};
    memcpy(initial_task.grid, grid, sizeof(initial_task.grid));

    pthread_t tid;
    pthread_create(&tid, NULL, solve_sudoku, (void*)&initial_task);
    pthread_join(tid, NULL);
}

int main() {
    int grid[SIZE][SIZE] = {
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

    printf("Sudoku Puzzle:\n");
    print_grid(grid);

    solve(grid);

    if (solved) {
        printf("\nSolved Sudoku:\n");
        print_grid(grid);
    } else {
        printf("No solution exists\n");
    }

    return 0;
}