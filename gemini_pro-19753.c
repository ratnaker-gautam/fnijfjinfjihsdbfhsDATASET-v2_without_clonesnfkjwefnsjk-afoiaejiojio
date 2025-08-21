//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Board size
#define BOARD_SIZE 8

// Piece types
enum PieceType {
    EMPTY,
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING
};

// Piece colors
enum PieceColor {
    WHITE,
    BLACK
};

// Square structure
typedef struct Square {
    enum PieceType piece_type;
    enum PieceColor piece_color;
} Square;

// Board structure
typedef struct Board {
    Square squares[BOARD_SIZE][BOARD_SIZE];
} Board;

// Initialize the board
void init_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->squares[i][j].piece_type = EMPTY;
            board->squares[i][j].piece_color = WHITE;
        }
    }

    // Set the pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->squares[1][i].piece_type = PAWN;
        board->squares[1][i].piece_color = BLACK;
        board->squares[6][i].piece_type = PAWN;
        board->squares[6][i].piece_color = WHITE;
    }

    // Set the rooks
    board->squares[0][0].piece_type = ROOK;
    board->squares[0][0].piece_color = BLACK;
    board->squares[0][7].piece_type = ROOK;
    board->squares[0][7].piece_color = BLACK;
    board->squares[7][0].piece_type = ROOK;
    board->squares[7][0].piece_color = WHITE;
    board->squares[7][7].piece_type = ROOK;
    board->squares[7][7].piece_color = WHITE;

    // Set the knights
    board->squares[0][1].piece_type = KNIGHT;
    board->squares[0][1].piece_color = BLACK;
    board->squares[0][6].piece_type = KNIGHT;
    board->squares[0][6].piece_color = BLACK;
    board->squares[7][1].piece_type = KNIGHT;
    board->squares[7][1].piece_color = WHITE;
    board->squares[7][6].piece_type = KNIGHT;
    board->squares[7][6].piece_color = WHITE;

    // Set the bishops
    board->squares[0][2].piece_type = BISHOP;
    board->squares[0][2].piece_color = BLACK;
    board->squares[0][5].piece_type = BISHOP;
    board->squares[0][5].piece_color = BLACK;
    board->squares[7][2].piece_type = BISHOP;
    board->squares[7][2].piece_color = WHITE;
    board->squares[7][5].piece_type = BISHOP;
    board->squares[7][5].piece_color = WHITE;

    // Set the queen
    board->squares[0][3].piece_type = QUEEN;
    board->squares[0][3].piece_color = BLACK;
    board->squares[7][3].piece_type = QUEEN;
    board->squares[7][3].piece_color = WHITE;

    // Set the king
    board->squares[0][4].piece_type = KING;
    board->squares[0][4].piece_color = BLACK;
    board->squares[7][4].piece_type = KING;
    board->squares[7][4].piece_color = WHITE;
}

// Print the board
void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board->squares[i][j].piece_type) {
                case EMPTY:
                    printf(" . ");
                    break;
                case PAWN:
                    printf(" P ");
                    break;
                case KNIGHT:
                    printf(" N ");
                    break;
                case BISHOP:
                    printf(" B ");
                    break;
                case ROOK:
                    printf(" R ");
                    break;
                case QUEEN:
                    printf(" Q ");
                    break;
                case KING:
                    printf(" K ");
                    break;
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Create a new board
    Board board;
    init_board(&board);

    // Print the board
    print_board(&board);

    return 0;
}