//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

// Enum to represent different pieces
typedef enum {
    EMPTY = 0, PAWN_W, PAWN_B, KING_W, KING_B, QUEEN_W, QUEEN_B, ROOK_W, ROOK_B, BISHOP_W, BISHOP_B, KNIGHT_W, KNIGHT_B
} Piece;

// Structure to represent the chess board
typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function to initialize the board
void init_board(ChessBoard *chessboard) {
    // Set up an empty board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessboard->board[i][j] = EMPTY;
        }
    }
    
    // Place pawns
    for (int j = 0; j < BOARD_SIZE; j++) {
        chessboard->board[1][j] = PAWN_W; // White Pawns
        chessboard->board[6][j] = PAWN_B; // Black Pawns
    }

    // Place the major pieces for each side
    chessboard->board[0][0] = chessboard->board[0][7] = ROOK_W;
    chessboard->board[0][1] = chessboard->board[0][6] = KNIGHT_W;
    chessboard->board[0][2] = chessboard->board[0][5] = BISHOP_W;
    chessboard->board[0][3] = QUEEN_W;
    chessboard->board[0][4] = KING_W;

    chessboard->board[7][0] = chessboard->board[7][7] = ROOK_B;
    chessboard->board[7][1] = chessboard->board[7][6] = KNIGHT_B;
    chessboard->board[7][2] = chessboard->board[7][5] = BISHOP_B;
    chessboard->board[7][3] = QUEEN_B;
    chessboard->board[7][4] = KING_B;
}

// Function to display the chess board
void display_board(const ChessBoard *chessboard) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (chessboard->board[i][j]) {
                case PAWN_W: printf(" P "); break;
                case PAWN_B: printf(" p "); break;
                case KING_W: printf(" K "); break;
                case KING_B: printf(" k "); break;
                case QUEEN_W: printf(" Q "); break;
                case QUEEN_B: printf(" q "); break;
                case ROOK_W: printf(" R "); break;
                case ROOK_B: printf(" r "); break;
                case BISHOP_W: printf(" B "); break;
                case BISHOP_B: printf(" b "); break;
                case KNIGHT_W: printf(" N "); break;
                case KNIGHT_B: printf(" n "); break;
                default: printf(" . "); break;
            }
        }
        printf("\n");
    }
}

// Function to generate pawn moves
void pawn_moves(const ChessBoard *chessboard, int x, int y) {
    if (chessboard->board[x][y] == PAWN_W) {
        if (x > 0) {
            if (chessboard->board[x-1][y] == EMPTY) {
                printf("Pawn can move to (%d, %d)\n", x-1, y);
            }
            if (y > 0 && chessboard->board[x-1][y-1] != EMPTY) {
                printf("Pawn can capture at (%d, %d)\n", x-1, y-1);
            }
            if (y < BOARD_SIZE - 1 && chessboard->board[x-1][y+1] != EMPTY) {
                printf("Pawn can capture at (%d, %d)\n", x-1, y+1);
            }
        }
    } else if (chessboard->board[x][y] == PAWN_B) {
        if (x < BOARD_SIZE - 1) {
            if (chessboard->board[x+1][y] == EMPTY) {
                printf("Pawn can move to (%d, %d)\n", x+1, y);
            }
            if (y > 0 && chessboard->board[x+1][y-1] != EMPTY) {
                printf("Pawn can capture at (%d, %d)\n", x+1, y-1);
            }
            if (y < BOARD_SIZE - 1 && chessboard->board[x+1][y+1] != EMPTY) {
                printf("Pawn can capture at (%d, %d)\n", x+1, y+1);
            }
        }
    }
}

int main() {
    ChessBoard chessboard;
    init_board(&chessboard);
    display_board(&chessboard);

    // Example of generating pawn moves for a specific position (e.g., white pawn at (1,4))
    printf("\nPawn moves for white pawn at (1,4):\n");
    pawn_moves(&chessboard, 1, 4);

    return 0;
}