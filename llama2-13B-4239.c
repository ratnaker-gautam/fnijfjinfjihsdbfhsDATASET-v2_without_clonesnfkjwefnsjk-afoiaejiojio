//LLAMA2-13B DATASET v1.0 Category: Chess engine ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

#define PIECE_BLACK "♟️"
#define PIECE_WHITE "♕"
#define PIECE_EMPTY "♞"

#define SQUARE_SIZE 50

typedef struct {
    char piece[2];
    int x;
    int y;
} square_t;

typedef struct {
    square_t squares[8][8];
    int turn;
} board_t;

void init_board(board_t *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board->squares[i][j].piece[0] = PIECE_EMPTY;
            board->squares[i][j].piece[1] = 0;
        }
    }
    board->turn = 1; // Black starts first
}

void print_board(board_t *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%c%c", board->squares[i][j].piece[0], board->squares[i][j].piece[1]);
        }
        printf("\n");
    }
}

void move_piece(board_t *board, int x, int y) {
    int i = x / SQUARE_SIZE;
    int j = y / SQUARE_SIZE;
    if (i < 8 && j < 8) {
        if (board->squares[i][j].piece[0] == PIECE_EMPTY) {
            board->squares[i][j].piece[0] = board->turn % 2 ? PIECE_WHITE : PIECE_BLACK;
            board->squares[i][j].piece[1] = board->turn;
            board->turn++;
            return;
        }
    }
    printf("Error: Invalid move! 😢\n");
}

int main() {
    srand(time(0));

    board_t board;
    init_board(&board);

    while (1) {
        print_board(&board);

        int x = rand() % 8;
        int y = rand() % 8;

        move_piece(&board, x, y);

        if (board.squares[7][7].piece[0] == PIECE_BLACK) {
            break;
        }
    }

    printf("Game Over! 😊\n");

    return 0;
}