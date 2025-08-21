//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Constants
#define BOARD_SIZE 8
#define NUM_PIECES 16

// Piece types
typedef enum {
    PAWN,
    ROOK,
    KNIGHT,
    BISHOP,
    QUEEN,
    KING
} PieceType;

// Piece colors
typedef enum {
    WHITE,
    BLACK
} PieceColor;

// Square state
typedef enum {
    EMPTY,
    OCCUPIED
} SquareState;

// Board square
typedef struct {
    PieceType type;
    PieceColor color;
    SquareState state;
} Square;

// Chess board
typedef Square Board[BOARD_SIZE][BOARD_SIZE];

// Initialize the chess board
void init_board(Board board) {
    // Loop through each square on the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // If the square is on the first or last row, place a piece
            if (i == 0 || i == BOARD_SIZE - 1) {
                board[i][j].type = ROOK;
                board[i][j].color = WHITE;
                board[i][j].state = OCCUPIED;
            } else if (i == 1 || i == BOARD_SIZE - 2) {
                board[i][j].type = PAWN;
                board[i][j].color = WHITE;
                board[i][j].state = OCCUPIED;
            } else if (i == BOARD_SIZE / 2) {
                if (j == 0 || j == BOARD_SIZE - 1) {
                    board[i][j].type = ROOK;
                    board[i][j].color = BLACK;
                    board[i][j].state = OCCUPIED;
                } else if (j == 1 || j == BOARD_SIZE - 2) {
                    board[i][j].type = KNIGHT;
                    board[i][j].color = BLACK;
                    board[i][j].state = OCCUPIED;
                } else if (j == 2 || j == BOARD_SIZE - 3) {
                    board[i][j].type = BISHOP;
                    board[i][j].color = BLACK;
                    board[i][j].state = OCCUPIED;
                } else if (j == 3) {
                    board[i][j].type = QUEEN;
                    board[i][j].color = BLACK;
                    board[i][j].state = OCCUPIED;
                } else if (j == 4) {
                    board[i][j].type = KING;
                    board[i][j].color = BLACK;
                    board[i][j].state = OCCUPIED;
                }
            } else {
                board[i][j].type = EMPTY;
                board[i][j].color = EMPTY;
            }
        }
    }
}

// Print the chess board
void print_board(Board board) {
    // Loop through each row on the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        // Loop through each column on the board
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Print the piece on the square
            switch (board[i][j].type) {
                case ROOK:
                    printf("R");
                    break;
                case KNIGHT:
                    printf("N");
                    break;
                case BISHOP:
                    printf("B");
                    break;
                case QUEEN:
                    printf("Q");
                    break;
                case KING:
                    printf("K");
                    break;
                case PAWN:
                    printf("P");
                    break;
                default:
                    printf(" ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Create a chess board
    Board board;

    // Initialize the chess board
    init_board(board);

    // Print the chess board
    print_board(board);

    return 0;
}