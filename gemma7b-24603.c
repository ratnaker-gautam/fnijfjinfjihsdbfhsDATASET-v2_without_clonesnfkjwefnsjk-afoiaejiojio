//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 6
#define MAX_MOVES 10

typedef struct Checker {
    int row, col, color, move_count;
} Checker;

Checker checkers[BOARD_SIZE][BOARD_SIZE];

void initialize_board() {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            checkers[r][c].row = r;
            checkers[r][c].col = c;
            checkers[r][c].color = 0;
            checkers[r][c].move_count = 0;
        }
    }
}

void place_checker(int row, int col, int color) {
    checkers[row][col].row = row;
    checkers[row][col].col = col;
    checkers[row][col].color = color;
}

int move_checker(int row, int col, int direction) {
    int new_row = checkers[row][col].row + direction;
    int new_col = checkers[row][col].col;

    if (new_row < 0 || new_row >= BOARD_SIZE || new_col < 0 || new_col >= BOARD_SIZE) {
        return 0;
    }

    if (checkers[new_row][new_col].color != 0) {
        return 0;
    }

    checkers[row][col].move_count++;
    checkers[new_row][new_col].row = new_row;
    checkers[new_row][new_col].col = new_col;

    return 1;
}

int main() {
    initialize_board();

    place_checker(2, 2, 1);
    place_checker(3, 2, 2);

    move_checker(2, 2, 1);
    move_checker(3, 2, -1);

    move_checker(2, 2, -1);
    move_checker(3, 2, 1);

    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            printf("(%d, %d) - Color: %d, Move Count: %d\n", checkers[r][c].row, checkers[r][c].col, checkers[r][c].color, checkers[r][c].move_count);
        }
    }

    return 0;
}