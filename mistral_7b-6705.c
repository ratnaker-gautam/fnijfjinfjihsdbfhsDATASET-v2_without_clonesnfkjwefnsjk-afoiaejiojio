//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: multivariable
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define SIDE_LEN (N*N)

int board[N][N];
int grid[N][N][N + 1];

bool is_valid(int row, int col, int val) {
    for (int i = 0; i < N; i++) {
        if (grid[row][col][val + 1]) {
            return false;
        }
    }

    for (int i = 0; i < N; i++) {
        if (grid[i][col][val + 1]) {
            return false;
        }
    }

    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + box_row][j + box_col][val + 1]) {
                return false;
            }
        }
    }

    return true;
}

void solve_sudoku(int row, int col) {
    if (row > N) {
        row = 0;
        col++;
    }

    if (col > N) {
        row++;
        col = 0;
    }

    if (board[row][col] != 0) {
        solve_sudoku(row, col + 1);
        return;
    }

    for (int i = 1; i <= N; i++) {
        if (is_valid(row, col, i)) {
            board[row][col] = i;
            grid[row][col][i] = true;
            solve_sudoku(row, col + 1);
            if (col < N) {
                grid[row][col][i] = false;
            }

            if (row < N) {
                grid[row + 1][col][i] = false;
            }

            if (board[row][col] != i) {
                board[row][col] = 0;
            }
        }
    }
}

int main(void) {
    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int val = rand() % (N + 1);
            if (val == 0) {
                val = rand() % (N + 1);
            }
            board[i][j] = val;
            grid[i][j][val] = true;
        }
    }

    printf("Initial board:\n");
    print_board(board);

    solve_sudoku(0, 0);

    printf("Solved board:\n");
    print_board(board);

    return EXIT_SUCCESS;
}

void print_board(int board[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (j > 0) {
                printf(" | ");
            }
            printf("%d ", board[i][j]);
        }
        printf("\n--");
        for (int j = 0; j < N; j++) {
            printf("---");
        }
        printf("\n");
    }
}