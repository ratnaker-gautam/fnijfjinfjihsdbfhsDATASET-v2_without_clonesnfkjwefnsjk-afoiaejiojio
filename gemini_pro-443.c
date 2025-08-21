//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Chess board size
#define BOARD_SIZE 8

// Piece types
typedef enum {
    EMPTY,
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING
} PieceType;

// Piece colors
typedef enum {
    WHITE,
    BLACK
} PieceColor;

// Square representation
typedef struct {
    PieceType type;
    PieceColor color;
} Square;

// Chess board
Square board[BOARD_SIZE][BOARD_SIZE];

// Initialize the chess board
void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = EMPTY;
            board[i][j].color = WHITE;
        }
    }

    // Place the pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i].type = PAWN;
        board[6][i].type = PAWN;
    }

    // Place the other pieces
    board[0][0].type = ROOK;
    board[0][1].type = KNIGHT;
    board[0][2].type = BISHOP;
    board[0][3].type = QUEEN;
    board[0][4].type = KING;
    board[0][5].type = BISHOP;
    board[0][6].type = KNIGHT;
    board[0][7].type = ROOK;

    board[7][0].type = ROOK;
    board[7][1].type = KNIGHT;
    board[7][2].type = BISHOP;
    board[7][3].type = QUEEN;
    board[7][4].type = KING;
    board[7][5].type = BISHOP;
    board[7][6].type = KNIGHT;
    board[7][7].type = ROOK;
}

// Print the chess board
void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j].type) {
                case EMPTY:
                    printf(" ");
                    break;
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
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the chess board
    initBoard();

    // Print the chess board
    printBoard();

    return 0;
}