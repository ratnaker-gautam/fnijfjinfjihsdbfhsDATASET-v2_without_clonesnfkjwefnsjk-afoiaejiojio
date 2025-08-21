//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char piece;
    Position position;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

void print_board(Board board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board.board[i][j].piece);
        }
        printf("\n");
    }
}

int main() {
    Board board;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].piece = ' ';
        }
    }

    // Place the pieces on the board
    board.board[0][0].piece = '♜';
    board.board[0][1].piece = '♞';
    board.board[0][2].piece = '♝';
    board.board[0][3].piece = '♛';
    board.board[0][4].piece = '♚';
    board.board[0][5].piece = '♝';
    board.board[0][6].piece = '♞';
    board.board[0][7].piece = '♜';
    for (int i = 0; i < BOARD_SIZE; i++) {
        board.board[1][i].piece = '♟';
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        board.board[6][i].piece = '♙';
    }
    board.board[7][0].piece = '♖';
    board.board[7][1].piece = '♘';
    board.board[7][2].piece = '♗';
    board.board[7][3].piece = '♕';
    board.board[7][4].piece = '♔';
    board.board[7][5].piece = '♗';
    board.board[7][6].piece = '♘';
    board.board[7][7].piece = '♖';

    // Print the board
    print_board(board);

    return 0;
}