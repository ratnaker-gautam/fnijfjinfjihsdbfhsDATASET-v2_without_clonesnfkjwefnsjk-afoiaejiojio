//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} PieceType;

typedef struct {
    PieceType type;
    bool isWhite; // true = white, false = black
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function Prototypes
void initializeBoard(ChessBoard* board);
void printBoard(const ChessBoard* board);
bool isValidMove(const ChessBoard* board, int srcRow, int srcCol, int destRow, int destCol);
void movePiece(ChessBoard* board, int srcRow, int srcCol, int destRow, int destCol);

void initializeBoard(ChessBoard* board) {
    // Initialize empty board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j].type = EMPTY;
            board->board[i][j].isWhite = false;
        }
    }

    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[1][i].type = PAWN;
        board->board[1][i].isWhite = true;
        board->board[6][i].type = PAWN;
        board->board[6][i].isWhite = false;
    }

    // Place major pieces
    PieceType majorPieces[] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[0][i].type = majorPieces[i];
        board->board[0][i].isWhite = true;
        board->board[7][i].type = majorPieces[i];
        board->board[7][i].isWhite = false;
    }
}

void printBoard(const ChessBoard* board) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = board->board[i][j];
            char c = '.';
            switch (piece.type) {
                case PAWN: c = piece.isWhite ? 'P' : 'p'; break;
                case KNIGHT: c = piece.isWhite ? 'N' : 'n'; break;
                case BISHOP: c = piece.isWhite ? 'B' : 'b'; break;
                case ROOK: c = piece.isWhite ? 'R' : 'r'; break;
                case QUEEN: c = piece.isWhite ? 'Q' : 'q'; break;
                case KING: c = piece.isWhite ? 'K' : 'k'; break;
                case EMPTY: c = '.'; break;
            }
            printf("%c ", c);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(const ChessBoard* board, int srcRow, int srcCol, int destRow, int destCol) {
    if (srcRow < 0 || srcRow >= BOARD_SIZE || srcCol < 0 || srcCol >= BOARD_SIZE || 
        destRow < 0 || destRow >= BOARD_SIZE || destCol < 0 || destCol >= BOARD_SIZE) {
        return false; // Out of bounds
    }
    
    Piece srcPiece = board->board[srcRow][srcCol];
    Piece destPiece = board->board[destRow][destCol];

    if (srcPiece.type == EMPTY || (destPiece.isWhite == srcPiece.isWhite)) {
        return false; // Invalid piece or destination occupied by same color
    }

    // Very basic movement validation (to be expanded)
    switch (srcPiece.type) {
        case PAWN:
            if (srcPiece.isWhite) {
                return (srcRow + 1 == destRow && srcCol == destCol && destPiece.type == EMPTY) ||
                       (srcRow + 1 == destRow && abs(srcCol - destCol) == 1 && destPiece.type != EMPTY);
            } else {
                return (srcRow - 1 == destRow && srcCol == destCol && destPiece.type == EMPTY) ||
                       (srcRow - 1 == destRow && abs(srcCol - destCol) == 1 && destPiece.type != EMPTY);
            }
        case KNIGHT:
            return (abs(srcRow - destRow) == 2 && abs(srcCol - destCol) == 1) ||
                   (abs(srcRow - destRow) == 1 && abs(srcCol - destCol) == 2);
        // More movement rules for other pieces would go here
        default:
            return false;
    }
}

void movePiece(ChessBoard* board, int srcRow, int srcCol, int destRow, int destCol) {
    if (isValidMove(board, srcRow, srcCol, destRow, destCol)) {
        board->board[destRow][destCol] = board->board[srcRow][srcCol]; // Move piece
        board->board[srcRow][srcCol].type = EMPTY; // Empty the src position
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    ChessBoard board;
    initializeBoard(&board);
    printBoard(&board);

    // Sample moves (with invalid move included)
    movePiece(&board, 1, 0, 3, 0); // Valid Pawn move
    printBoard(&board);
    movePiece(&board, 3, 0, 3, 1); // Invalid (no piece to move)
    printBoard(&board);
    movePiece(&board, 1, 1, 3, 2); // Valid Pawn capture
    printBoard(&board);

    return 0;
}