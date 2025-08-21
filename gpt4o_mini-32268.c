//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdbool.h>
#define N 9

// Act I: The Declaration of the Board
int grid[N][N] = {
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

// Act II: The Functions of Fate
void printGrid() {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

bool findEmpty(int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

bool isValid(int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

bool solveSudoku() {
    int row, col;
    if (!findEmpty(&row, &col)) {
        return true; // The board is filled
    }
    for (int num = 1; num <= 9; num++) {
        if (isValid(row, col, num)) {
            grid[row][col] = num; // The num is a noble suitor
            if (solveSudoku()) {
                return true; // The lovers unite!
            }
            grid[row][col] = 0; // The bonding failed, unrequited love
        }
    }
    return false; // A tragedy befalls
}

// Act III: The Finale Awaits
int main() {
    printf("Alas! The Current State of the Board:\n");
    printGrid();
    if (solveSudoku()) {
        printf("And here lies the solved board:\n");
        printGrid();
    } else {
        printf("O woe! This sudoku cannot be solved.\n");
    }
    return 0;
}