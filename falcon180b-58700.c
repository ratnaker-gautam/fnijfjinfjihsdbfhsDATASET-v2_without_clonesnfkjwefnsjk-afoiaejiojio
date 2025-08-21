//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_TRIES 100

int board[MAX_SIZE][MAX_SIZE];
int empty_row, empty_col;

void init_board() {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }
    empty_row = 0;
    empty_col = 0;
}

int is_valid(int row, int col, int num) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if ((row / 3 == i && col / 3 == j) || (row / 3 == j && col / 3 == i)) {
                if (board[(row / 3) * 3 + (i * 3)][(col / 3) * 3 + (j * 3)] == num) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

int solve_sudoku() {
    int i, j, k, empty_count = 0;
    int row, col;
    int num;
    srand(time(NULL));
    init_board();
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                empty_row = i;
                empty_col = j;
            }
        }
    }
    while (empty_count < MAX_SIZE * MAX_SIZE) {
        row = rand() % MAX_SIZE;
        col = rand() % MAX_SIZE;
        if (board[row][col] == 0) {
            for (k = 1; k <= MAX_SIZE; k++) {
                if (is_valid(row, col, k)) {
                    board[row][col] = k;
                    if (solve_sudoku()) {
                        return 1;
                    } else {
                        board[row][col] = 0;
                    }
                }
            }
            empty_count++;
        }
    }
    return 0;
}

int main() {
    int i, j;
    init_board();
    if (solve_sudoku()) {
        printf("Sudoku solved!\n");
    } else {
        printf("No solution found.\n");
    }
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    return 0;
}