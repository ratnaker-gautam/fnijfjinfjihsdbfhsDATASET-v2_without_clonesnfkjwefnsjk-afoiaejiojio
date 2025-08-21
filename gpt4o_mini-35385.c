//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <unistd.h>

#define SIZE 9
#define SUBGRID_SIZE 3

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

pthread_mutex_t lock;

bool isSafe(int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num)
            return false;
    }
  
    int startRow = row - row % SUBGRID_SIZE, startCol = col - col % SUBGRID_SIZE;
    for (int i = 0; i < SUBGRID_SIZE; i++)
        for (int j = 0; j < SUBGRID_SIZE; j++)
            if (grid[i + startRow][j + startCol] == num)
                return false;
  
    return true;
}

void *solveSudoku(void *arg) {
    int *coords = (int *)arg;
    int row = coords[0];
    int col = coords[1];

    for (int num = 1; num <= SIZE; num++) {
        pthread_mutex_lock(&lock);
        if (isSafe(row, col, num)) {
            grid[row][col] = num;
            pthread_mutex_unlock(&lock);

            int nextRow = row, nextCol = col + 1;
            if (nextCol == SIZE) {
                nextCol = 0;
                nextRow++;
            }

            if (nextRow == SIZE) {
                pthread_exit(NULL);
            }

            int nextCoords[2] = {nextRow, nextCol};          
            solveSudoku((void *)nextCoords);           
            if (grid[nextRow][nextCol] == 0) {
                pthread_mutex_lock(&lock);
            }
            grid[row][col] = 0; // backtrack
        } else {
            pthread_mutex_unlock(&lock);
        }
    }
    pthread_exit(NULL);
}

void printGrid() {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

int main() {
    pthread_mutex_init(&lock, NULL);

    printf("Original Sudoku Grid:\n");
    printGrid();

    int startCoords[2] = {0, 0};
    pthread_t thread;
    pthread_create(&thread, NULL, solveSudoku, (void *)startCoords);
    pthread_join(thread, NULL);

    printf("\nSolved Sudoku Grid:\n");
    printGrid();
    
    pthread_mutex_destroy(&lock);
    return 0;
}