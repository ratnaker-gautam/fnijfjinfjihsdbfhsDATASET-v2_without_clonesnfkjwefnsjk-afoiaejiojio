//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: futuristic
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

typedef struct {
    int grid[SIZE][SIZE];
} Sudoku;

void initializeSudoku(Sudoku *sudoku);
void printSudoku(Sudoku sudoku);
bool isSafe(Sudoku sudoku, int row, int col, int num);
bool solveSudoku(Sudoku *sudoku);
bool findEmptyPosition(Sudoku sudoku, int *row, int *col);
void copySudoku(Sudoku source, Sudoku *destination);

int main() {
    Sudoku sudoku;
    initializeSudoku(&sudoku);
    
    printf("Initial Sudoku Puzzle:\n");
    printSudoku(sudoku);
    
    if (solveSudoku(&sudoku)) {
        printf("\nSolved Sudoku Puzzle:\n");
        printSudoku(sudoku);
    } else {
        printf("\nNo solution exists for the given Sudoku puzzle.\n");
    }
    
    return 0;
}

void initializeSudoku(Sudoku *sudoku) {
    int initial[SIZE][SIZE] = {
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
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            sudoku->grid[i][j] = initial[i][j];
        }
    }
}

void printSudoku(Sudoku sudoku) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", sudoku.grid[i][j]);
        }
        printf("\n");
    }
}

bool isSafe(Sudoku sudoku, int row, int col, int num) {
    // Check if the number is not in the given row or column
    for (int x = 0; x < SIZE; x++) {
        if (sudoku.grid[row][x] == num || sudoku.grid[x][col] == num) {
            return false;
        }
    }

    // Check if the number is not in the 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudoku.grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

bool solveSudoku(Sudoku *sudoku) {
    int row, col;

    // Find an empty position in the grid
    if (!findEmptyPosition(*sudoku, &row, &col)) {
        return true; // No empty position left, solved
    }

    // Try digits from 1 to 9
    for (int num = 1; num <= 9; num++) {
        if (isSafe(*sudoku, row, col, num)) {
            sudoku->grid[row][col] = num; // Place the number

            // Recursively attempt to solve from here
            if (solveSudoku(sudoku)) {
                return true;
            }
            // If it didn't work out, reset and try next number
            sudoku->grid[row][col] = 0;
        }
    }
    return false; // Backtrack
}

bool findEmptyPosition(Sudoku sudoku, int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (sudoku.grid[*row][*col] == 0) {
                return true; // Found an empty position
            }
        }
    }
    return false; // No empty position left
}