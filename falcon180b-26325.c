//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9
#define TRUE 1
#define FALSE 0

void init(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int isValid(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num)
            return FALSE;
    }
    for (j = 0; j < SIZE; j++) {
        if (board[j][col] == num)
            return FALSE;
    }
    int startRow = row - row % SIZE;
    int startCol = col - col % SIZE;
    for (i = startRow; i < startRow + SIZE; i++) {
        for (j = startCol; j < startCol + SIZE; j++) {
            if (board[i][j] == num)
                return FALSE;
        }
    }
    return TRUE;
}

int backtrack(int board[SIZE][SIZE], int row, int col) {
    if (col == SIZE) {
        row++;
        col = 0;
    }
    if (row == SIZE) {
        return TRUE;
    }
    if (col > SIZE) {
        return FALSE;
    }
    if (board[row][col] == 0) {
        int i;
        for (i = 1; i <= SIZE; i++) {
            if (isValid(board, row, col, i)) {
                board[row][col] = i;
                if (backtrack(board, row, col + 1))
                    return TRUE;
                board[row][col] = 0;
            }
        }
        return FALSE;
    } else {
        return backtrack(board, row, col + 1);
    }
}

int main() {
    int board[SIZE][SIZE];
    int i, j;
    int input;

    init(board);

    printf("Enter the Sudoku puzzle:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            scanf("%d", &input);
            board[i][j] = input;
        }
    }

    if (backtrack(board, 0, 0)) {
        printf("The solution is:\n");
        printBoard(board);
    } else {
        printf("No solution found.\n");
    }

    return 0;
}