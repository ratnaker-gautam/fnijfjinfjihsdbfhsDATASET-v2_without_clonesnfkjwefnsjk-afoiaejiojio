//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: romantic
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// The heart of our romance - the beautiful Sudoku grid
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

// The muse, our love; we must check if a number is safe
bool isSafe(int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num)
            return false;
    }

    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num)
                return false;

    return true;
}

// The passion, the deep desire to fill the empty cells with love
bool solveSudoku() {
    int row, col, empty = 0;
    bool found = false;

    // Searching for a cell that is as empty as the night sky
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                empty++;
                found = true;
                break;
            }
        }
        if (found) break;
    }

    // If there's no empty cell, love prevails, and we've embraced the solution
    if (!found) return true;

    // Trying each number, from 1 to 9, to find our soulmate 
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(row, col, num)) {
            grid[row][col] = num;

            // Recursively call to find the next empty cell that is yearning for love
            if (solveSudoku())
                return true;
        }

        // If it was not meant to be, retreat like the tides, and try the next
        grid[row][col] = 0;
    }

    // Our hearts may break, but we will return false until love is found among the numbers
    return false;
}

// The grand gesture - printing the lovely solution
void printGrid() {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++)
            printf("%d ", grid[r][d]);
        printf("\n");
    }
}

// The star-crossed lovers, where we begin our journey
int main() {
    printf("Initial Sudoku Puzzle:\n");
    printGrid();

    if (solveSudoku()) {
        printf("\nSudoku Solved With Love:\n");
        printGrid();
    } else {
        printf("\nNo solution exists, darling.\n");
    }

    return 0;
}