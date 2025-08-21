//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

int sudoku[SIZE][SIZE] = {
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

void printSudoku() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isSafe(int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (sudoku[row][x] == num || sudoku[x][col] == num) {
            return 0;
        }
    }

    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudoku[i + startRow][j + startCol] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solveSudoku() {
    int row, col, foundEmpty = 0;
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (sudoku[row][col] == 0) {
                foundEmpty = 1;
                break;
            }
        }
        if (foundEmpty) break;
    }
    
    if (!foundEmpty) return 1; // Solved

    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(row, col, num)) {
            sudoku[row][col] = num;
            if (solveSudoku()) {
                return 1;
            }
            sudoku[row][col] = 0; // Reset on backtrack
        }
    }
    
    return 0; // Trigger backtracking
}

int main() {
    printf("Sudoku Puzzle Before Solving:\n");
    printSudoku();
    
    if (solveSudoku()) {
        printf("Sudoku Puzzle After Solving:\n");
        printSudoku();
    } else {
        printf("No solution exists for the Sudoku Puzzle.\n");
    }
    
    return 0;
}