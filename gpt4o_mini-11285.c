//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9
#define SUBGRID_SIZE 3

// Function prototypes
void printBoard(int board[SIZE][SIZE]);
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int board[SIZE][SIZE]);
bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col);

// The cunning detective's Sudoku solver
void printBoard(int board[SIZE][SIZE]) {
    printf("     -------------------------------------\n");
    for (int row = 0; row < SIZE; row++) {
        printf("     | ");
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", board[row][col]);
            if ((col + 1) % SUBGRID_SIZE == 0 && col != SIZE - 1) {
                printf("| ");
            }
        }
        printf("|\n");
        if ((row + 1) % SUBGRID_SIZE == 0 && row != SIZE - 1) {
            printf("     | -----------+-----------+-----------|\n");
        }
    }
    printf("     -------------------------------------\n");
}

bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    // Check the row and column for any duplicates
    for (int x = 0; x < SIZE; x++) {
        if (board[row][x] == num || board[x][col] == num) {
            return false; // A rogue number found!
        }
    }

    // Check the subgrid for any duplicates
    int startRow = row - row % SUBGRID_SIZE;
    int startCol = col - col % SUBGRID_SIZE;
    for (int i = 0; i < SUBGRID_SIZE; i++) {
        for (int j = 0; j < SUBGRID_SIZE; j++) {
            if (board[i + startRow][j + startCol] == num) {
                return false; // The traitor is hiding here!
            }
        }
    }
    return true; // A safe bet indeed!
}

bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;
    
    // Find an empty location to explore
    if (!findEmptyLocation(board, &row, &col)) {
        return true; // Puzzle solved, my dear Watson!
    }

    // Attempt every number from 1 to 9
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num; // The detective places a suspect number

            // Recursively attempt to solve with this number
            if (solveSudoku(board)) {
                return true; // If the puzzle is solved, we have cracked the case!
            }

            // Backtrack if no solution is found
            board[row][col] = 0; // The suspect has an alibi!
        }
    }
    return false; // The puzzle remains unsolved; another day for investigation!
}

bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0) {
                return true; // An empty cell detected, we shall investigate!
            }
        }
    }
    return false; // No empty cells, the case is closed!
}

int main() {
    int board[SIZE][SIZE] = {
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

    printf("The labyrinth of Sudoku's complexity:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("\nThe solution to the riddle revealed:\n");
        printBoard(board);
    } else {
        printf("Alas! No solution found for this cunning puzzle.\n");
    }

    return 0;
}