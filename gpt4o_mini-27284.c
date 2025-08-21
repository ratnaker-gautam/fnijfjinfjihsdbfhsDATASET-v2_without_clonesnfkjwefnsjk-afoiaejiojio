//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdbool.h>

#define UNASSIGNED 0
#define N 9

// The great detective, Sherlock Holmes, intelligently presumes the rules of Sudoku.
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check if the number is already in this row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) {
            return false;
        }
    }
    
    // Check if the number is already in this column
    for (int y = 0; y < N; y++) {
        if (grid[y][col] == num) {
            return false;
        }
    }
    
    // Check the 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

// With the sharpness of his mind, Holmes solves the enigma of finding an unassigned location.
bool findUnassignedLocation(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == UNASSIGNED) {
                return true;
            }
        }
    }
    return false;
}

// The detective carries out the ritual of solving the puzzle.
bool solveSudoku(int grid[N][N]) {
    int row, col;
    
    // Find an unassigned position in the grid
    if (!findUnassignedLocation(grid, &row, &col)) {
        return true; // If there is no unassigned position, we are done!
    }

    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Assign num to this unassigned position
            
            // Recursively attempt to solve the Sudoku
            if (solveSudoku(grid)) {
                return true;
            }

            // If unsuccessful, backtrack and reset the position
            grid[row][col] = UNASSIGNED; 
        }
    }
    return false; // Trigger backtracking
}

// Our illustrious detective also needs a method to display the solution.
void printGrid(int grid[N][N]) {
    printf("Solution:\n");
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

// In the spirit of his brilliant deductions, lets create the grid.
void initializeGrid(int grid[N][N]) {
    int gridTemplate[N][N] = {
        {5, 3, UNASSIGNED, UNASSIGNED, 7, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED},
        {6, UNASSIGNED, UNASSIGNED, 1, 9, 5, UNASSIGNED, UNASSIGNED, UNASSIGNED},
        {UNASSIGNED, 9, 8, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED},
        {8, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, 3},
        {4, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, 3, UNASSIGNED, UNASSIGNED, 1},
        {7, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6},
        {UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, 8, UNASSIGNED},
        {UNASSIGNED, UNASSIGNED, UNASSIGNED, 4, 1, 9, UNASSIGNED, UNASSIGNED, 5},
        {UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, UNASSIGNED, 7, 9}
    };
    
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            grid[i][j] = gridTemplate[i][j];
}

int main() {
    int grid[N][N];
    initializeGrid(grid);

    printf("Input Sudoku:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printGrid(grid);
    } else {
        printf("No Solution Exists.");
    }

    return 0;
}