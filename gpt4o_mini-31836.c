//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdbool.h>

#define N 9
#define EMPTY 0

void print_board(int board[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", board[r][d]);
        }
        printf("\n");
    }
}

bool is_safe(int board[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (board[row][x] == num || board[x][col] == num ||
            board[row - row % 3 + x / 3][col - col % 3 + x % 3] == num) {
            return false;
        }
    }
    return true;
}

bool find_empty_location(int board[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (board[*row][*col] == EMPTY) {
                return true;
            }
        }
    }
    return false;
}

bool sudoku_solver(int board[N][N]) {
    int row, col;

    if (!find_empty_location(board, &row, &col)) {
        return true; // Puzzle solved
    }

    for (int num = 1; num <= 9; num++) {
        if (is_safe(board, row, col, num)) {
            board[row][col] = num;

            if (sudoku_solver(board)) {
                return true;
            }

            board[row][col] = EMPTY; // Backtrack
        }
    }
    return false;
}

int main() {
    int board[N][N] = {
        {5, 3, EMPTY, EMPTY, 7, EMPTY, EMPTY, EMPTY, EMPTY},
        {6, EMPTY, EMPTY, 1, 9, 5, EMPTY, EMPTY, EMPTY},
        {EMPTY, 9, 8, EMPTY, EMPTY, EMPTY, EMPTY, 6, EMPTY},
        {8, EMPTY, EMPTY, EMPTY, 6, EMPTY, EMPTY, EMPTY, 3},
        {4, EMPTY, EMPTY, 8, EMPTY, 3, EMPTY, EMPTY, 1},
        {7, EMPTY, EMPTY, EMPTY, 2, EMPTY, EMPTY, EMPTY, 6},
        {EMPTY, 6, EMPTY, EMPTY, EMPTY, EMPTY, 2, 8, EMPTY},
        {EMPTY, EMPTY, EMPTY, 4, 1, 9, EMPTY, EMPTY, 5},
        {EMPTY, EMPTY, EMPTY, EMPTY, 8, EMPTY, EMPTY, 7, 9}
    };

    printf("Alas, fair Sudoku, thy fate in my hands!\n");
    if (sudoku_solver(board)) {
        printf("The solved Sudoku, ah, a sight most divine:\n");
        print_board(board);
    } else {
        printf("Oh woe! The board is devoid of solution, as bitter as the night.\n");
    }

    return 0;
}