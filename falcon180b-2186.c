//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define MAX_ATTEMPTS 100000
#define ROWS 9
#define COLS 9
#define GRID_SIZE 81

int grid[GRID_SIZE];
int attempts = 0;
int finished = 0;

void printGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        if (i % 9 == 0 && i!= 0) {
            printf("\n");
        }
        printf("%2d ", grid[i]);
    }
}

void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i] = 0;
    }
}

void placeNumber(int num, int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        grid[row * COLS + col] = num;
    }
}

int isRowValid(int row, int num) {
    for (int i = 0; i < COLS; i++) {
        if (grid[row * COLS + i] == num) {
            return 0;
        }
    }
    return 1;
}

int isColValid(int col, int num) {
    for (int i = 0; i < ROWS; i++) {
        if (grid[i * COLS + col] == num) {
            return 0;
        }
    }
    return 1;
}

int isBoxValid(int row, int col, int num) {
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (int i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (grid[i * COLS + j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int isValid(int row, int col, int num) {
    return isRowValid(row, num) && isColValid(col, num) && isBoxValid(row, col, num);
}

void solveSudoku() {
    int row = 0, col = 0;
    while (!finished) {
        if (attempts > MAX_ATTEMPTS) {
            printf("Max attempts reached, program terminated.\n");
            exit(0);
        }
        if (row >= ROWS) {
            row = 0;
            col++;
        }
        if (col >= COLS) {
            finished = 1;
            break;
        }
        int num = 1;
        while (num <= 9 &&!isValid(row, col, num)) {
            num++;
        }
        if (num > 9) {
            row++;
            col--;
        } else {
            placeNumber(num, row, col);
            row++;
        }
    }
}

int main() {
    srand(time(NULL));
    initializeGrid();
    for (int i = 0; i < GRID_SIZE; i++) {
        placeNumber(rand() % 9 + 1, rand() % ROWS, rand() % COLS);
    }
    solveSudoku();
    printGrid();
    return 0;
}