//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9

// Function prototypes
void printGrid(int grid[SIZE][SIZE]);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col);
bool isSubgridSafe(int grid[SIZE][SIZE], int startRow, int startCol, int num);
float calculateStatisticalDistribution(int grid[SIZE][SIZE]);

// Function to print the Sudoku grid
void printGrid(int grid[SIZE][SIZE]) {
    printf("\n");
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf(" %d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Function to check if 'num' can be placed in the given cell
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int d = 0; d < 3; d++) {
            if (grid[r + startRow][d + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

// Function to solve the Sudoku using backtracking
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;
    if (!findEmptyLocation(grid, &row, &col)) {
        return true; // puzzle solved
    }
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;
            if (solveSudoku(grid)) {
                return true;
            }
            grid[row][col] = 0; // backtrack
        }
    }
    return false;
}

// Function to find an empty location in the Sudoku grid
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true; // empty cell found
            }
        }
    }
    return false; // no empty cells found
}

// Function to calculate the statistical distribution of numbers in the Sudoku grid
float calculateStatisticalDistribution(int grid[SIZE][SIZE]) {
    int count[SIZE + 1] = {0}; // 1 to 9
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            if (grid[r][d] != 0) {
                count[grid[r][d]]++;
            }
        }
    }
    float sum = 0;
    for (int i = 1; i <= SIZE; i++) {
        sum += count[i];
    }
    float mean = sum / SIZE;
    return mean; // return the mean of the distribution
}

// Main function to run the Sudoku solver and display results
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

    printf("Initial Sudoku grid:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku grid:\n");
        printGrid(grid);

        float meanDistribution = calculateStatisticalDistribution(grid);
        printf("\nStatistical mean of number distribution: %.2f\n", meanDistribution);
    } else {
        printf("No solution exists for the provided Sudoku puzzle.\n");
    }

    return 0;
}