//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    EMPTY,
    WHITE,
    BLACK
} Piece;

typedef struct {
    Piece piece;
    Position position;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
} Board;

void printBoard(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board->board[i][j].piece) {
                case EMPTY:
                    printf("  ");
                    break;
                case WHITE:
                    printf("W ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    Board board;

    // Initialize the board to empty
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].piece = EMPTY;
        }
    }

    // Place the starting pieces on the board
    board.board[0][0].piece = BLACK;
    board.board[0][1].piece = BLACK;
    board.board[0][2].piece = BLACK;
    board.board[0][3].piece = BLACK;
    board.board[0][4].piece = BLACK;
    board.board[0][5].piece = BLACK;
    board.board[0][6].piece = BLACK;
    board.board[0][7].piece = BLACK;
    board.board[1][0].piece = BLACK;
    board.board[1][1].piece = BLACK;
    board.board[1][2].piece = BLACK;
    board.board[1][3].piece = BLACK;
    board.board[1][4].piece = BLACK;
    board.board[1][5].piece = BLACK;
    board.board[1][6].piece = BLACK;
    board.board[1][7].piece = BLACK;
    board.board[6][0].piece = WHITE;
    board.board[6][1].piece = WHITE;
    board.board[6][2].piece = WHITE;
    board.board[6][3].piece = WHITE;
    board.board[6][4].piece = WHITE;
    board.board[6][5].piece = WHITE;
    board.board[6][6].piece = WHITE;
    board.board[6][7].piece = WHITE;
    board.board[7][0].piece = WHITE;
    board.board[7][1].piece = WHITE;
    board.board[7][2].piece = WHITE;
    board.board[7][3].piece = WHITE;
    board.board[7][4].piece = WHITE;
    board.board[7][5].piece = WHITE;
    board.board[7][6].piece = WHITE;
    board.board[7][7].piece = WHITE;

    // Print the board
    printBoard(&board);

    return 0;
}