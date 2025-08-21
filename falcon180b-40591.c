//Falcon-180B DATASET v1.0 Category: Recursive ; Style: multivariable
#include <stdio.h>

// Function to print a 2D array
void printArray(int arr[][10], int row, int col) {
    int i, j;
    for(i=0; i<row; i++) {
        for(j=0; j<col; j++)
            printf("%d ", arr[i][j]);
        printf("\n");
    }
}

// Function to check if element can be placed in the sudoku grid
int canPlace(int grid[9][9], int row, int col, int num) {
    // Check row
    for(int i=0; i<9; i++)
        if(grid[row][i] == num)
            return 0;

    // Check column
    for(int i=0; i<9; i++)
        if(grid[i][col] == num)
            return 0;

    // Check 3x3 box
    int boxRow = row - row%3;
    int boxCol = col - col%3;
    for(int i=boxRow; i<boxRow+3; i++) {
        for(int j=boxCol; j<boxCol+3; j++) {
            if(grid[i][j] == num)
                return 0;
        }
    }
    return 1;
}

// Function to solve the sudoku grid using backtracking
void solveSudoku(int grid[9][9], int row, int col) {
    if(row == 9) {
        printArray(grid, 9, 9);
        return;
    }
    col++;
    if(col == 10) {
        row++;
        col = 0;
    }
    if(grid[row][col]!= 0) {
        solveSudoku(grid, row, col);
        return;
    }
    for(int num=1; num<=9; num++) {
        if(canPlace(grid, row, col, num)) {
            grid[row][col] = num;
            solveSudoku(grid, row, col);
        }
    }
    grid[row][col] = 0;
}

int main() {
    int grid[9][9];
    // Initialize the grid with zeros
    for(int i=0; i<9; i++)
        for(int j=0; j<9; j++)
            grid[i][j] = 0;

    // Place some numbers in the grid
    grid[0][0] = 5;
    grid[0][3] = 3;
    grid[0][6] = 7;
    grid[1][1] = 6;
    grid[1][5] = 8;
    grid[2][2] = 4;
    grid[3][4] = 1;
    grid[4][7] = 9;
    grid[5][8] = 2;

    // Solve the sudoku grid
    solveSudoku(grid, 0, 0);

    return 0;
}