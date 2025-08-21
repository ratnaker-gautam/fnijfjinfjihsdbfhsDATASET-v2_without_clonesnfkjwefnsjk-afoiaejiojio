//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY,
    BLACK,
    RED,
    KING_BLACK,
    KING_RED
} piece_t;

typedef struct {
    piece_t pieces[BOARD_SIZE][BOARD_SIZE];
} board_t;

void init_board(board_t *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i < 3 && (i + j) % 2 == 0) {
                board->pieces[i][j] = BLACK;
            } else if (i > 4 && (i + j) % 2 == 0) {
                board->pieces[i][j] = RED;
            } else {
                board->pieces[i][j] = EMPTY;
            }
        }
    }
}

void print_board(board_t *board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board->pieces[i][j]) {
                case EMPTY:
                    printf("  ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case RED:
                    printf("R ");
                    break;
                case KING_BLACK:
                    printf("KB");
                    break;
                case KING_RED:
                    printf("KR");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    board_t board;
    init_board(&board);
    print_board(&board);
    return 0;
}