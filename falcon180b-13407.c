//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9
#define M 9
#define MAX_SIZE 100
#define MAX_BACKTRACKING_STEPS 1000

typedef struct {
    int row;
    int col;
    int value;
} Cell;

void print_board(int board[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (board[i][j] == 0) {
                printf("_ ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

int is_valid(int board[N][M], int row, int col, int value) {
    int start_row = (row / 3) * 3;
    int start_col = (col / 3) * 3;

    for (int i = start_row; i < start_row + 3; i++) {
        for (int j = start_col; j < start_col + 3; j++) {
            if (board[i][j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

int backtrack(int board[N][M], int row, int col) {
    if (row == N && col == M) {
        return 1;
    }

    if (row > N || col > M) {
        return 0;
    }

    if (col == M) {
        row++;
        col = 0;
    }

    if (board[row][col] == 0) {
        for (int value = 1; value <= MAX_SIZE; value++) {
            if (is_valid(board, row, col, value)) {
                board[row][col] = value;
                if (backtrack(board, row, col + 1)) {
                    return 1;
                }
                board[row][col] = 0;
            }
        }
        return 0;
    } else {
        return backtrack(board, row, col + 1);
    }
}

int main() {
    int board[N][M];
    int start_time, end_time;

    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            board[i][j] = rand() % MAX_SIZE + 1;
        }
    }

    start_time = clock();
    backtrack(board, 0, 0);
    end_time = clock();

    printf("Sudoku solved in %dms\n", (end_time - start_time) * 1000 / CLOCKS_PER_SEC);

    print_board(board);

    return 0;
}