//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK, NONE } Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef struct {
    Piece board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessboard) {
    // Initialize empty board
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            chessboard->board[i][j] = (Piece){ EMPTY, NONE };
    
    // Set up initial positions
    Piece initialPieces[2][SIZE] = {
        { { ROOK, WHITE }, { KNIGHT, WHITE }, { BISHOP, WHITE }, { QUEEN, WHITE },
          { KING, WHITE }, { BISHOP, WHITE }, { KNIGHT, WHITE }, { ROOK, WHITE } },
        { { ROOK, BLACK }, { KNIGHT, BLACK }, { BISHOP, BLACK }, { QUEEN, BLACK },
          { KING, BLACK }, { BISHOP, BLACK }, { KNIGHT, BLACK }, { ROOK, BLACK } }
    };

    for (int j = 0; j < SIZE; j++) {
        chessboard->board[0][j] = initialPieces[0][j];
        chessboard->board[1][j] = (Piece){ PAWN, WHITE };
        chessboard->board[6][j] = (Piece){ PAWN, BLACK };
        chessboard->board[7][j] = initialPieces[1][j];
    }
}

void printBoard(ChessBoard *chessboard) {
    char pieceChars[] = { ' ', 'P', 'R', 'N', 'B', 'Q', 'K' };

    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d  ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            Piece p = chessboard->board[i][j];
            char displayChar = (p.type != EMPTY) ? (p.color == WHITE ? pieceChars[p.type] : pieceChars[p.type] + 32) : '.';
            printf("%c ", displayChar);
        }
        printf("\n");
    }
    printf("   a b c d e f g h\n");
}

int isValidMove(ChessBoard *chessboard, int startRow, int startCol, int endRow, int endCol) {
    Piece piece = chessboard->board[startRow][startCol];
    
    if (piece.color == NONE || piece.type == EMPTY)
        return 0;  // No piece at start

    // Basic validation: Check if the end position is within the boundaries of the board
    if (endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE)
        return 0;

    // Implement specific movement rules per piece

    // Pawn movement
    if (piece.type == PAWN) {
        if (piece.color == WHITE) {
            if (startCol == endCol && endRow == startRow + 1 && chessboard->board[endRow][endCol].type == EMPTY) {
                return 1; // Move forward
            }
            if (startCol == endCol && startRow == 1 && endRow == startRow + 2 && chessboard->board[endRow][endCol].type == EMPTY) {
                return 1; // Move forward two spaces
            }
            if (abs(endCol - startCol) == 1 && endRow == startRow + 1 && chessboard->board[endRow][endCol].color == BLACK) {
                return 1; // Capture
            }
        } else {
            if (startCol == endCol && endRow == startRow - 1 && chessboard->board[endRow][endCol].type == EMPTY) {
                return 1; // Move forward
            }
            if (startCol == endCol && startRow == 6 && endRow == startRow - 2 && chessboard->board[endRow][endCol].type == EMPTY) {
                return 1; // Move forward two spaces
            }
            if (abs(endCol - startCol) == 1 && endRow == startRow - 1 && chessboard->board[endRow][endCol].color == WHITE) {
                return 1; // Capture
            }
        }
    }

    // Add rules for other pieces (rook, knight, bishop, queen, king)

    return 0; // If no valid move is found
}

void movePiece(ChessBoard *chessboard, int startRow, int startCol, int endRow, int endCol) {
    if (!isValidMove(chessboard, startRow, startCol, endRow, endCol)) {
        printf("Invalid move!\n");
        return;
    }
    chessboard->board[endRow][endCol] = chessboard->board[startRow][startCol];
    chessboard->board[startRow][startCol] = (Piece){ EMPTY, NONE }; // Empty the start position
}

int main() {
    ChessBoard chessboard;
    initializeBoard(&chessboard);
    printBoard(&chessboard);
    
    char command[10];
    while (1) {
        printf("Enter move (e.g., e2 e4) or type 'exit': ");
        fgets(command, sizeof(command), stdin);

        if (strcmp(command, "exit\n") == 0)
            break;

        // Parse input and transform to board indices
        char from[3], to[3];
        sscanf(command, "%s %s", from, to);
        int startRow = from[1] - '1';
        int startCol = from[0] - 'a';
        int endRow = to[1] - '1';
        int endCol = to[0] - 'a';

        movePiece(&chessboard, startRow, startCol, endRow, endCol);
        printBoard(&chessboard);
    }

    return 0;
}