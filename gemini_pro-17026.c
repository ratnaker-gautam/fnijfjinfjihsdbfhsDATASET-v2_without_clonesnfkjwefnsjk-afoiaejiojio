//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define PIECES 6
#define PAWN 0
#define KNIGHT 1
#define BISHOP 2
#define ROOK 3
#define QUEEN 4
#define KING 5

#define WHITE 0
#define BLACK 1

#define EMPTY 0

#define BOARD_SIZE 8

typedef struct {
    uint8_t piece;
    uint8_t color;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
} Board;

void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board->board[i][j].piece) {
                case PAWN:
                    printf("P");
                    break;
                case KNIGHT:
                    printf("N");
                    break;
                case BISHOP:
                    printf("B");
                    break;
                case ROOK:
                    printf("R");
                    break;
                case QUEEN:
                    printf("Q");
                    break;
                case KING:
                    printf("K");
                    break;
                default:
                    printf(" ");
                    break;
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
            board.board[i][j].piece = EMPTY;
            board.board[i][j].color = EMPTY;
        }
    }

    // Place the pieces
    board.board[0][0].piece = ROOK;
    board.board[0][0].color = WHITE;
    board.board[0][1].piece = KNIGHT;
    board.board[0][1].color = WHITE;
    board.board[0][2].piece = BISHOP;
    board.board[0][2].color = WHITE;
    board.board[0][3].piece = QUEEN;
    board.board[0][3].color = WHITE;
    board.board[0][4].piece = KING;
    board.board[0][4].color = WHITE;
    board.board[0][5].piece = BISHOP;
    board.board[0][5].color = WHITE;
    board.board[0][6].piece = KNIGHT;
    board.board[0][6].color = WHITE;
    board.board[0][7].piece = ROOK;
    board.board[0][7].color = WHITE;

    board.board[7][0].piece = ROOK;
    board.board[7][0].color = BLACK;
    board.board[7][1].piece = KNIGHT;
    board.board[7][1].color = BLACK;
    board.board[7][2].piece = BISHOP;
    board.board[7][2].color = BLACK;
    board.board[7][3].piece = QUEEN;
    board.board[7][3].color = BLACK;
    board.board[7][4].piece = KING;
    board.board[7][4].color = BLACK;
    board.board[7][5].piece = BISHOP;
    board.board[7][5].color = BLACK;
    board.board[7][6].piece = KNIGHT;
    board.board[7][6].color = BLACK;
    board.board[7][7].piece = ROOK;
    board.board[7][7].color = BLACK;

    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].piece = PAWN;
            board.board[i][j].color = WHITE;
        }
    }

    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].piece = PAWN;
            board.board[i][j].color = BLACK;
        }
    }

    // Print the board
    print_board(&board);

    return 0;
}