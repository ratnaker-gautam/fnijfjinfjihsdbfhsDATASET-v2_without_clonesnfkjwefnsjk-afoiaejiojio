//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: relaxed
// A relaxed C Chess engine - let's play!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Chessboard dimensions
#define BOARD_SIZE 8

// Piece types
typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} Piece;

// Colors
typedef enum {
    WHITE, BLACK
} Color;

// Square
typedef struct {
    Piece piece;
    Color color;
} Square;

// Board
typedef Square Board[BOARD_SIZE][BOARD_SIZE];

// Initialize the board
void initBoard(Board board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].piece = EMPTY;
            board[i][j].color = WHITE;
        }
    }

    // Pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i].piece = PAWN;
        board[1][i].color = BLACK;
        board[6][i].piece = PAWN;
        board[6][i].color = WHITE;
    }

    // Knights
    board[0][1].piece = KNIGHT;
    board[0][6].piece = KNIGHT;
    board[7][1].piece = KNIGHT;
    board[7][6].piece = KNIGHT;

    // Bishops
    board[0][2].piece = BISHOP;
    board[0][5].piece = BISHOP;
    board[7][2].piece = BISHOP;
    board[7][5].piece = BISHOP;

    // Rooks
    board[0][0].piece = ROOK;
    board[0][7].piece = ROOK;
    board[7][0].piece = ROOK;
    board[7][7].piece = ROOK;

    // Queen
    board[0][3].piece = QUEEN;
    board[7][3].piece = QUEEN;

    // King
    board[0][4].piece = KING;
    board[7][4].piece = KING;
}

// Print the board
void printBoard(Board board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j].piece) {
                case EMPTY: printf(" ."); break;
                case PAWN: printf(" P"); break;
                case KNIGHT: printf(" N"); break;
                case BISHOP: printf(" B"); break;
                case ROOK: printf(" R"); break;
                case QUEEN: printf(" Q"); break;
                case KING: printf(" K"); break;
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    Board board;

    // Initialize the board
    initBoard(board);

    // Print the board
    printBoard(board);

    return 0;
}