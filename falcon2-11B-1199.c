//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: automated
#include <stdio.h>
#include <stdbool.h>

void print_board(int board[9][9], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d", board[i][j]);
            if (j == size - 1) {
                printf("\n");
            } else {
                printf(" ");
            }
        }
    }
}

bool is_valid(int board[9][9], int x, int y, int value) {
    // Check row
    for (int i = 0; i < 9; i++) {
        if (board[x][i] == value && x!= i) {
            return false;
        }
    }

    // Check column
    for (int j = 0; j < 9; j++) {
        if (board[j][y] == value && y!= j) {
            return false;
        }
    }

    // Check box
    int box_x = x - (x % 3);
    int box_y = y - (y % 3);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[box_x + i][box_y + j] == value && (box_x + i!= x || box_y + j!= y)) {
                return false;
            }
        }
    }

    return true;
}

void solve_sudoku(int board[9][9]) {
    // Check if board is already solved
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                return;
            }
        }
    }

    // Find an empty cell
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                int x = i / 3 * 3 + j / 3;
                int y = j % 3;
                for (int value = 1; value <= 9; value++) {
                    if (is_valid(board, x, y, value)) {
                        board[i][j] = value;
                        solve_sudoku(board);
                        board[i][j] = 0;
                    }
                }
                return;
            }
        }
    }
}

int main() {
    int board[9][9] = {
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
    print_board(board, 9);
    solve_sudoku(board);
    print_board(board, 9);
    return 0;
}