//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9

typedef struct {
    int board[N][N];
    int num_solutions;
} puzzle_t;

void print_puzzle(puzzle_t *puzzle) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", puzzle->board[i][j]);
        }
        printf("\n");
    }
}

int is_safe(puzzle_t *puzzle, int row, int col, int num) {
    for (int i = 0; i < N; i++) {
        if (puzzle->board[row][i] == num) {
            return 0;
        }
        if (puzzle->board[i][col] == num) {
            return 0;
        }
    }

    int box_row = row / 3;
    int box_col = col / 3;

    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (puzzle->board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku(puzzle_t *puzzle) {
    int row, col;

    if (!find_unassigned_location(puzzle, &row, &col)) {
        return 1;
    }

    for (int num = 1; num <= N; num++) {
        if (is_safe(puzzle, row, col, num)) {
            puzzle->board[row][col] = num;

            if (solve_sudoku(puzzle)) {
                return 1;
            }

            puzzle->board[row][col] = 0;
        }
    }

    return 0;
}

int find_unassigned_location(puzzle_t *puzzle, int *row, int *col) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (puzzle->board[i][j] == 0) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }

    return 0;
}

int main() {
    puzzle_t puzzle;

    memset(puzzle.board, 0, sizeof(puzzle.board));

    puzzle.board[0][0] = 5;
    puzzle.board[0][1] = 3;
    puzzle.board[0][4] = 7;
    puzzle.board[1][0] = 6;
    puzzle.board[1][3] = 1;
    puzzle.board[1][4] = 9;
    puzzle.board[1][5] = 5;
    puzzle.board[2][1] = 9;
    puzzle.board[2][2] = 8;
    puzzle.board[2][7] = 6;
    puzzle.board[3][0] = 8;
    puzzle.board[3][4] = 6;
    puzzle.board[3][8] = 3;
    puzzle.board[4][0] = 4;
    puzzle.board[4][3] = 8;
    puzzle.board[4][5] = 3;
    puzzle.board[4][8] = 1;
    puzzle.board[5][0] = 7;
    puzzle.board[5][4] = 2;
    puzzle.board[5][8] = 6;
    puzzle.board[6][2] = 6;
    puzzle.board[6][7] = 2;
    puzzle.board[6][8] = 8;
    puzzle.board[7][3] = 4;
    puzzle.board[7][4] = 1;
    puzzle.board[7][5] = 9;
    puzzle.board[7][8] = 5;
    puzzle.board[8][4] = 8;
    puzzle.board[8][7] = 7;
    puzzle.board[8][8] = 9;

    if (solve_sudoku(&puzzle)) {
        print_puzzle(&puzzle);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}