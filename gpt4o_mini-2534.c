//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define N 9

typedef struct {
    int board[N][N];
} Sudoku;

void printBoard(Sudoku* s);
bool isSafe(Sudoku* s, int row, int col, int num);
bool solveSudoku(Sudoku* s);
bool findEmpty(Sudoku* s, int* row, int* col);

int main() {
    Sudoku s = {
        .board = {
            {5, 3, 0, 0, 7, 0, 0, 0, 0},
            {6, 0, 0, 1, 9, 5, 0, 0, 0},
            {0, 9, 8, 0, 0, 0, 0, 6, 0},
            {8, 0, 0, 0, 6, 0, 0, 0, 3},
            {4, 0, 0, 8, 0, 3, 0, 0, 1},
            {7, 0, 0, 0, 2, 0, 0, 0, 6},
            {0, 6, 0, 0, 0, 0, 2, 8, 0},
            {0, 0, 0, 4, 1, 9, 0, 0, 5},
            {0, 0, 0, 0, 8, 0, 0, 7, 9}
        }
    };

    printf("Alas, dear friends! Behold the board of fate:\n");
    printBoard(&s);

    if (solveSudoku(&s)) {
        printf("Now the puzzle is solved, with love applied:\n");
        printBoard(&s);
    } else {
        printf("O, cruel fate! The board hath no solution.\n");
    }

    return 0;
}

void printBoard(Sudoku* s) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", s->board[row][col]);
        }
        printf("\n");
    }
}

bool isSafe(Sudoku* s, int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (s->board[row][x] == num || s->board[x][col] == num) {
            return false;
        }
    }

    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (s->board[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

bool solveSudoku(Sudoku* s) {
    int row, col;
    if (!findEmpty(s, &row, &col)) {
        return true; // Solved!
    }

    for (int num = 1; num <= N; num++) {
        if (isSafe(s, row, col, num)) {
            s->board[row][col] = num;

            if (solveSudoku(s)) {
                return true;
            }

            s->board[row][col] = 0; // Reset on backtrack
        }
    }
    return false; // No solution found
}

bool findEmpty(Sudoku* s, int* row, int* col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (s->board[*row][*col] == 0) {
                return true; // Found an empty cell
            }
        }
    }
    return false; // No empty cell found
}