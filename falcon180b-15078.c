//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int val;
    int row;
    int col;
} Cell;

void printBoard(int board[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void initBoard(int board[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = 0;
        }
    }
}

int isValid(int board[9][9], int row, int col, int val) {
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == val || board[i][col] == val) {
            return 0;
        }
    }
    int subRow = (row / 3) * 3;
    int subCol = (col / 3) * 3;
    for (int i = subRow; i < subRow + 3; i++) {
        for (int j = subCol; j < subCol + 3; j++) {
            if (board[i][j] == val) {
                return 0;
            }
        }
    }
    return 1;
}

int backtrack(int board[9][9], int row, int col) {
    if (col == 8) {
        col = 0;
        row++;
    }
    if (row == 9) {
        return 1;
    }
    if (col > 8) {
        return 0;
    }
    if (board[row][col]!= 0) {
        return backtrack(board, row, col + 1);
    }
    for (int i = 1; i <= 9; i++) {
        if (isValid(board, row, col, i)) {
            board[row][col] = i;
            if (backtrack(board, row, col + 1)) {
                return 1;
            }
            board[row][col] = 0;
        }
    }
    return 0;
}

int main() {
    int board[9][9];
    initBoard(board);
    int row, col;
    printf("Enter the starting row and column:\n");
    scanf("%d %d", &row, &col);
    board[row][col] = 1;
    if (backtrack(board, row, col + 1)) {
        printf("Solution:\n");
        printBoard(board);
    } else {
        printf("No solution found.\n");
    }
    return 0;
}