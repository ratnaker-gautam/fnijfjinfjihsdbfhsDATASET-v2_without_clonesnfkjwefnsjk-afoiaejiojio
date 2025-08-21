//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define N 6

bool is_full(int board[N][N], int row, int col) {
    int count = 0;
    if (row > 0) count += board[row - 1][col];
    if (row < N - 1) count += board[row + 1][col];
    if (col > 0) count += board[row][col - 1];
    if (col < N - 1) count += board[row][col + 1];
    return count == 3;
}

void print_board(int board[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            printf(is_full(board, i, j) ? "F " : "O ");
        }
        printf("\n");
    }
}

void simulate_drop(int board[N][N], int col) {
    for (int row = 0; row < N; ++row) {
        if (board[row][col] == 0) {
            board[row][col] = 1;
            for (int drop_row = row; drop_row < N; ++drop_row) {
                if (is_full(board, drop_row, col)) {
                    board[drop_row][col] = 1;
                    simulate_drop(board, col);
                    break;
                }
            }
            break;
        }
    }
}

int main() {
    int board[N][N] = {0};

    for (int col = 0; col < N; ++col) {
        simulate_drop(board, col);
        print_board(board);
        printf("\n");
    }

    return 0;
}