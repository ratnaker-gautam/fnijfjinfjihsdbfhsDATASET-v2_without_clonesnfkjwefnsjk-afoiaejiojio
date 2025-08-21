//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    Position position;
    int color; // 1 for white, -1 for black
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->board[i][j].color == 0) {
                printf("  ");
            } else if (board->board[i][j].color == 1) {
                printf(" W");
            } else {
                printf(" B");
            }
        }
        printf("\n");
    }
}

int main() {
    Board board;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].position.row = i;
            board.board[i][j].position.col = j;
            board.board[i][j].color = 0;
        }
    }

    // Place the starting pieces on the board
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                board.board[i][j].color = -1;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                board.board[i][j].color = 1;
            }
        }
    }

    // Print the board
    print_board(&board);

    return 0;
}