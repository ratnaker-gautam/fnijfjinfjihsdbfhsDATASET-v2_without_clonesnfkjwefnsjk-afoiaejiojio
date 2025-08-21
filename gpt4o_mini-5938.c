//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: curious
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// Fun characters to represent the Sudoku grid
const char BLOCK_CHAR = '#';
const char HORIZONTAL_LINE = '-';
const char VERTICAL_LINE = '|';

// Function to print the Sudoku grid
void print_grid(int grid[SIZE][SIZE]) {
    printf("\nSudoku Grid:\n");
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf(" %d ", grid[r][d]);
            if ((d + 1) % 3 == 0 && d < SIZE - 1) printf(VERTICAL_LINE);
        }
        printf("\n");
        if ((r + 1) % 3 == 0 && r < SIZE - 1) {
            for (int i = 0; i < 21; i++) {
                printf("%c", HORIZONTAL_LINE);
            }
            printf("\n");
        }
    }
    printf("\n");
}

// Check if a number can be placed in a given spot
bool is_safe(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num)
            return false;
    }

    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num)
                return false;

    return true;
}

// The magical function that attempts to solve the puzzle
bool solve_sudoku(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                for (int num = 1; num <= SIZE; num++) {
                    if (is_safe(grid, row, col, num)) {
                        grid[row][col] = num;
                        if (solve_sudoku(grid))
                            return true;
                        grid[row][col] = 0; // Backtrack
                    }
                }
                return false; // Triggering backtrack
            }
        }
    }
    return true; // The grid is solved!
}

// Let's blow some wind into our main function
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

    printf("Welcome to the Delightful Sudoku Solver!\n");
    printf("Let's dive into the mystery of numbers...\n");

    print_grid(grid); // Display the grid before solving

    if (solve_sudoku(grid)) {
        printf("Eureka! The puzzle has been solved!\n");
        print_grid(grid); // Display the grid after solving
    } else {
        printf("Alas! There seems to be no solution for this puzzle!\n");
    }

    return 0;
}