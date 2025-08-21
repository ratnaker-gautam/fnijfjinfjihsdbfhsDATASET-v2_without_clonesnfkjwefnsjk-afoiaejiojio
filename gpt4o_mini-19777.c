//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

enum PieceType {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
};

enum Player { WHITE, BLACK };

typedef struct {
    enum PieceType type;
    enum Player player;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    // Initialize empty board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessBoard->board[i][j].type = EMPTY;
        }
    }

    // Set up pieces for both players
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[1][i].type = PAWN;
        chessBoard->board[1][i].player = WHITE;
        chessBoard->board[6][i].type = PAWN;
        chessBoard->board[6][i].player = BLACK;
    }
    
    chessBoard->board[0][0].type = chessBoard->board[0][7].type = ROOK;
    chessBoard->board[0][1].type = chessBoard->board[0][6].type = KNIGHT;
    chessBoard->board[0][2].type = chessBoard->board[0][5].type = BISHOP;
    chessBoard->board[0][3].type = QUEEN;
    chessBoard->board[0][4].type = KING;

    chessBoard->board[0][0].player = chessBoard->board[0][1].player = chessBoard->board[0][2].player =
    chessBoard->board[0][3].player = chessBoard->board[0][4].player = WHITE;

    chessBoard->board[7][0].type = chessBoard->board[7][7].type = ROOK;
    chessBoard->board[7][1].type = chessBoard->board[7][6].type = KNIGHT;
    chessBoard->board[7][2].type = chessBoard->board[7][5].type = BISHOP;
    chessBoard->board[7][3].type = QUEEN;
    chessBoard->board[7][4].type = KING;

    chessBoard->board[7][0].player = chessBoard->board[7][1].player = chessBoard->board[7][2].player =
    chessBoard->board[7][3].player = chessBoard->board[7][4].player = BLACK;
}

void printBoard(const ChessBoard *chessBoard) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            char pieceChar;
            switch(chessBoard->board[i][j].type) {
                case PAWN: pieceChar = 'P'; break;
                case KNIGHT: pieceChar = 'N'; break;
                case BISHOP: pieceChar = 'B'; break;
                case ROOK: pieceChar = 'R'; break;
                case QUEEN: pieceChar = 'Q'; break;
                case KING: pieceChar = 'K'; break;
                default: pieceChar = '.'; break;
            }
            if (chessBoard->board[i][j].player == BLACK)
                pieceChar = pieceChar + 'a' - 'A'; // Black pieces are lowercase

            printf("%c ", pieceChar);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

bool isMoveValid(const ChessBoard *chessBoard, int startRow, int startCol, int endRow, int endCol) {
    // Basic validation (add more rules as necessary)
    if (endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) {
        return false; // Out of bounds
    }
    
    const Piece *startPiece = &chessBoard->board[startRow][startCol];
    const Piece *endPiece = &chessBoard->board[endRow][endCol];

    if (startPiece->type == EMPTY || 
        (startPiece->player == endPiece->player)) {
        return false; // Invalid move
    }

    return true; // For now, assume all moves are valid
}

void makeMove(ChessBoard *chessBoard, int startRow, int startCol, int endRow, int endCol) {
    if (isMoveValid(chessBoard, startRow, startCol, endRow, endCol)) {
        chessBoard->board[endRow][endCol] = chessBoard->board[startRow][startCol];
        chessBoard->board[startRow][startCol].type = EMPTY;
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);

    bool gameRunning = true;
    while (gameRunning) {
        printBoard(&chessBoard);

        int startRow, startCol, endRow, endCol;
        printf("Enter your move (startRow startCol endRow endCol): ");
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);

        // Convert input from 1-indexed to 0-indexed
        makeMove(&chessBoard, startRow - 1, startCol - 1, endRow - 1, endCol - 1);
    }

    return 0;
}