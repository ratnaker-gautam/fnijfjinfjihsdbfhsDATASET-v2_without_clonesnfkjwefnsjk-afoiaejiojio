//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>

#define BOARD_SIZE 9
#define SQUARE_SIZE 9
#define NUM_SQUARES BOARD_SIZE * BOARD_SIZE

typedef struct {
    int value;
    bool is_filled;
} square_t;

square_t board[BOARD_SIZE][BOARD_SIZE];

bool is_valid(int row, int col, int num) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[row][i].is_filled && board[row][i].value == num) {
            return false;
        }
        if (board[i][col].is_filled && board[i][col].value == num) {
            return false;
        }
    }

    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (i == row / 3 && j == col / 3) {
                continue;
            }
            if (board[i + box_row][j + box_col].is_filled &&
                board[i + box_row][j + box_col].value == num) {
                return false;
            }
        }
    }

    return true;
}

void print_board(void) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j].value);
        }
        printf("\n");
    }
    printf("\n");
}

void solve_sudoku(int row, int col) {
    if (row == BOARD_SIZE) {
        row = 0;
        col++;
    }

    if (col > BOARD_SIZE) {
        if (row == BOARD_SIZE) {
            print_board();
            exit(EXIT_SUCCESS);
        } else {
            col = 0;
        }
    }

    if (board[row][col].is_filled) {
        solve_sudoku(row, col + 1);
        return;
    }

    for (int num = 1; num <= NUM_SQUARES; num++) {
        if (is_valid(row, col, num)) {
            board[row][col].value = num;
            solve_sudoku(row, col + 1);
            if (row == BOARD_SIZE && col == BOARD_SIZE) {
                return;
            } else {
                board[row][col].value = 0;
            }
        }
    }

    board[row][col].value = 0;
}

void init_board(void) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].is_filled = false;
        }
    }

    int numbers[] = {
        3, 0, 6, 5, 0, 8, 4, 0, 0,
        5, 2, 0, 0, 0, 0, 0, 0, 0,
        0, 8, 7, 0, 0, 0, 0, 3, 1,
        0, 0, 3, 0, 1, 0, 0, 8, 0,
        9, 0, 0, 8, 6, 3, 0, 0, 5,
        0, 5, 0, 0, 9, 0, 6, 0, 0,
        1, 3, 0, 0, 0, 0, 2, 5, 0,
        0, 0, 0, 0, 0, 0, 0, 7, 4,
        4, 0, 0, 2, 0, 6, 0, 0, 8
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (numbers[i * BOARD_SIZE + j] != 0) {
                board[i][j].value = numbers[i * BOARD_SIZE + j];
                board[i][j].is_filled = true;
            }
        }
    }
}

int main(void) {
    srand(time(NULL));
    init_board();

    int row = 0;
    int col = 0;
    if (!board[row][col].is_filled) {
        solve_sudoku(row, col);
    } else {
        usleep(100000); // Sleep for a short time to avoid flooding the terminal
        main(); // Recursive call to solve the unsolved part of the board
    }

    return EXIT_SUCCESS;
}