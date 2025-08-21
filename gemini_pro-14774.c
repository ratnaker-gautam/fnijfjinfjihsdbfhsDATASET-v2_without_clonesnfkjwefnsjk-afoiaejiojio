//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 9

int puzzle[BOARD_SIZE][BOARD_SIZE] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},

    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},

    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
};

bool is_valid(int row, int col, int num) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (puzzle[row][i] == num || puzzle[i][col] == num) {
            return false;
        }
    }

    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (puzzle[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool solve() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (puzzle[row][col] == 0) {
                for (int num = 1; num <= BOARD_SIZE; num++) {
                    if (is_valid(row, col, num)) {
                        puzzle[row][col] = num;
                        if (solve()) {
                            return true;
                        } else {
                            puzzle[row][col] = 0;
                        }
                    }
                }

                return false;
            }
        }
    }

    return true;
}

void print_puzzle() {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%d ", puzzle[row][col]);
        }
        printf("\n");
    }
}

int main() {
    if (solve()) {
        print_puzzle();
    } else {
        printf("No solution found.\n");
    }

    return 0;
}