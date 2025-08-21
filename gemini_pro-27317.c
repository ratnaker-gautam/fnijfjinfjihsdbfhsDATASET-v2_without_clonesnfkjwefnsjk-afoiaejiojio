//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PIECE_EMPTY 0
#define PIECE_PAWN 1
#define PIECE_KNIGHT 2
#define PIECE_BISHOP 3
#define PIECE_ROOK 4
#define PIECE_QUEEN 5
#define PIECE_KING 6
#define PIECE_WHITE 0
#define PIECE_BLACK 1

typedef struct {
    int piece;
    int color;
} square_t;

typedef struct {
    square_t board[BOARD_SIZE][BOARD_SIZE];
} board_t;

void print_board(board_t *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board->board[i][j].piece) {
                case PIECE_EMPTY:
                    printf(" ");
                    break;
                case PIECE_PAWN:
                    printf("P");
                    break;
                case PIECE_KNIGHT:
                    printf("N");
                    break;
                case PIECE_BISHOP:
                    printf("B");
                    break;
                case PIECE_ROOK:
                    printf("R");
                    break;
                case PIECE_QUEEN:
                    printf("Q");
                    break;
                case PIECE_KING:
                    printf("K");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    board_t board;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].piece = PIECE_EMPTY;
            board.board[i][j].color = PIECE_WHITE;
        }
    }

    // Place the pieces on the board
    board.board[0][0].piece = PIECE_ROOK;
    board.board[0][1].piece = PIECE_KNIGHT;
    board.board[0][2].piece = PIECE_BISHOP;
    board.board[0][3].piece = PIECE_QUEEN;
    board.board[0][4].piece = PIECE_KING;
    board.board[0][5].piece = PIECE_BISHOP;
    board.board[0][6].piece = PIECE_KNIGHT;
    board.board[0][7].piece = PIECE_ROOK;
    for (int i = 0; i < BOARD_SIZE; i++) {
        board.board[1][i].piece = PIECE_PAWN;
    }
    for (int i = 2; i < BOARD_SIZE - 2; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].piece = PIECE_EMPTY;
        }
    }
    for (int i = 6; i < BOARD_SIZE; i++) {
        board.board[i][7].piece = PIECE_PAWN;
    }
    board.board[7][0].piece = PIECE_ROOK;
    board.board[7][1].piece = PIECE_KNIGHT;
    board.board[7][2].piece = PIECE_BISHOP;
    board.board[7][3].piece = PIECE_QUEEN;
    board.board[7][4].piece = PIECE_KING;
    board.board[7][5].piece = PIECE_BISHOP;
    board.board[7][6].piece = PIECE_KNIGHT;
    board.board[7][7].piece = PIECE_ROOK;

    // Print the board
    print_board(&board);

    return 0;
}