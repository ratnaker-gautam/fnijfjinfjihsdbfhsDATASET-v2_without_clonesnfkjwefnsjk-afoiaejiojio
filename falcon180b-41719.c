//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

typedef struct {
    int row;
    int col;
} Cell;

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    int start_row = (row / SIZE) * SIZE;
    int start_col = (col / SIZE) * SIZE;

    for (int i = start_row; i < start_row + SIZE; i++) {
        for (int j = start_col; j < start_col + SIZE; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solve(int board[SIZE][SIZE], int row, int col) {
    if (row == SIZE - 1 && col == SIZE - 1) {
        return 1;
    }

    if (col == SIZE - 1) {
        return solve(board, row + 1, 0);
    } else if (row == SIZE - 1) {
        return solve(board, 0, col + 1);
    }

    for (int num = 1; num <= SIZE; num++) {
        if (is_valid(board, row, col, num)) {
            board[row][col] = num;
            if (solve(board, row, col + 1)) {
                return 1;
            }
        }
    }

    return 0;
}

int main() {
    int board[SIZE][SIZE];
    int i, j;

    // Initialize the board with zeros
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Get user input for the board
    printf("Enter the Sudoku board:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            scanf("%d", &board[i][j]);
        }
    }

    // Solve the Sudoku board
    solve(board, 0, 0);

    // Print the solved board
    printf("Solved Sudoku board:\n");
    print_board(board);

    return 0;
}