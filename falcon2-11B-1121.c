//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>

void solve_sudoku(int grid[9][9], int size, int row, int col) {
    // Base case: Sudoku is solved
    if (row == size && col == size) {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (grid[i][j]!= 0) {
                    printf("%d ", grid[i][j]);
                }
            }
            printf("\n");
        }
        printf("Sudoku is solved!\n");
        return;
    }

    // Check if the current cell is empty
    if (grid[row][col] == 0) {
        // Check if the current cell can only have 1 number
        for (int i = 0; i < size; i++) {
            if (grid[row][i] == 0 && grid[i][col] == 0) {
                grid[row][col] = i + 1;
                solve_sudoku(grid, size, row, col + 1);
                grid[row][col] = 0; // Backtrack
            }
        }
    }

    // Check if the current cell can only have 2 numbers
    for (int i = 0; i < size; i++) {
        if (grid[row][i] == 0 && grid[i][col] == 0) {
            grid[row][col] = i + 1;
            solve_sudoku(grid, size, row + 1, col);
            grid[row][col] = 0; // Backtrack
        }
    }
}

int main() {
    int grid[9][9] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    solve_sudoku(grid, 9, 0, 0);

    return 0;
}