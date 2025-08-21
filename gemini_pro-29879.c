//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int is_king;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void init_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j].position.x = i;
            board->board[i][j].position.y = j;
            board->board[i][j].is_king = 0;

            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    board->board[i][j].is_king = 1;
                }
                board->board[i][j].is_king = 1;
            }
        }
    }
}

void print_board(Board *board) {
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j].is_king) {
                printf("K ");
            } else if (board->board[i][j].is_king) {
                printf("k ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    Board board;
    init_board(&board);
    print_board(&board);

    return 0;
}