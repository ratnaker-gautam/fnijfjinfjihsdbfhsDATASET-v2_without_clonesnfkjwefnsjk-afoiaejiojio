//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 9

#define EMPTY -1
#define DIGIT_MAX 9

typedef struct {
    char puzzle[BOARD_SIZE][BOARD_SIZE];
    int solved[BOARD_SIZE][BOARD_SIZE];
} Board;

Board board;

void print_board(const Board* b) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", b->puzzle[i][j]);
        }
        printf("\n");
    }
}

void print_solved_board(const Board* b) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", b->solved[i][j]);
        }
        printf("\n");
    }
}

int is_valid(const Board* b, int x, int y, int digit) {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        if (b->puzzle[x][i] == digit) {
            return 0;
        }
    }

    for (j = 0; j < BOARD_SIZE; j++) {
        if (b->puzzle[j][y] == digit) {
            return 0;
        }
    }

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (b->puzzle[i][j] == digit) {
                return 0;
            }
        }
    }

    return 1;
}

void solve(Board* b) {
    int x, y, digit;
    int i;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (x = 0; x < BOARD_SIZE; x++) {
            for (y = 0; y < BOARD_SIZE; y++) {
                if (b->puzzle[x][y] == EMPTY) {
                    for (digit = 1; digit <= DIGIT_MAX; digit++) {
                        if (is_valid(b, x, y, digit)) {
                            b->solved[x][y] = digit;
                            solve(b);
                            if (b->solved[x][y]!= digit) {
                                b->solved[x][y] = EMPTY;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

int main() {
    Board b;
    int i;

    for (i = 0; i < BOARD_SIZE; i++) {
        b.puzzle[i][i] = (char) '2';
        b.solved[i][i] = 2;
    }

    b.puzzle[3][3] = (char) '3';
    b.solved[3][3] = 3;

    solve(&b);

    print_solved_board(&b);

    return 0;
}