//Code Llama-13B DATASET v1.0 Category: Checkers Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define NUM_ROWS 8
#define NUM_COLS 8

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int is_king;
    int player;
    int row;
    int col;
} Checker;

typedef struct {
    Checker checkers[NUM_ROWS][NUM_COLS];
    int num_checkers;
} CheckerBoard;

void print_board(CheckerBoard* board) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            Checker checker = board->checkers[i][j];
            if (checker.is_king) {
                printf("K");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void initialize_board(CheckerBoard* board) {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            Checker checker;
            checker.is_king = 0;
            checker.player = 0;
            checker.row = i;
            checker.col = j;
            board->checkers[i][j] = checker;
        }
    }
    board->num_checkers = NUM_ROWS * NUM_COLS;
}

void move_checker(CheckerBoard* board, Position from, Position to) {
    Checker checker = board->checkers[from.row][from.col];
    board->checkers[from.row][from.col].is_king = 0;
    board->checkers[from.row][from.col].player = 0;
    board->checkers[to.row][to.col] = checker;
    board->checkers[to.row][to.col].is_king = 1;
    board->checkers[to.row][to.col].player = 1;
}

void remove_checker(CheckerBoard* board, Position pos) {
    Checker checker = board->checkers[pos.row][pos.col];
    board->checkers[pos.row][pos.col].is_king = 0;
    board->checkers[pos.row][pos.col].player = 0;
    board->num_checkers--;
}

int main() {
    CheckerBoard board;
    initialize_board(&board);
    print_board(&board);
    Position from, to;
    from.row = 0;
    from.col = 0;
    to.row = 1;
    to.col = 1;
    move_checker(&board, from, to);
    print_board(&board);
    remove_checker(&board, to);
    print_board(&board);
    return 0;
}