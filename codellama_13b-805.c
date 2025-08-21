//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define SUDOKU_SIZE 9

int board[SUDOKU_SIZE][SUDOKU_SIZE];
int solved[SUDOKU_SIZE][SUDOKU_SIZE];

int is_unique(int n) {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        for (int j = 0; j < SUDOKU_SIZE; j++) {
            if (solved[i][j] == n) {
                return 0;
            }
        }
    }
    return 1;
}

void print_board(int board[SUDOKU_SIZE][SUDOKU_SIZE]) {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        for (int j = 0; j < SUDOKU_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int solve_sudoku(int board[SUDOKU_SIZE][SUDOKU_SIZE]) {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        for (int j = 0; j < SUDOKU_SIZE; j++) {
            if (board[i][j] == 0) {
                for (int n = 1; n <= SUDOKU_SIZE; n++) {
                    if (is_unique(n)) {
                        board[i][j] = n;
                        if (solve_sudoku(board)) {
                            return 1;
                        } else {
                            board[i][j] = 0;
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int board[SUDOKU_SIZE][SUDOKU_SIZE] = {
        { 0, 0, 0, 2, 0, 0, 0, 0, 0 },
        { 0, 0, 5, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 2, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 }
    };
    print_board(board);
    if (solve_sudoku(board)) {
        printf("Solved!\n");
        print_board(board);
    } else {
        printf("Unsolvable.\n");
    }
    return 0;
}