//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    Piece piece;
    Color color;
} Square;

typedef struct {
    Square board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    memset(chessBoard, 0, sizeof(ChessBoard));

    // Placing pieces
    chessBoard->board[0][0] = (Square){ROOK, BLACK};
    chessBoard->board[0][1] = (Square){KNIGHT, BLACK};
    chessBoard->board[0][2] = (Square){BISHOP, BLACK};
    chessBoard->board[0][3] = (Square){QUEEN, BLACK};
    chessBoard->board[0][4] = (Square){KING, BLACK};
    chessBoard->board[0][5] = (Square){BISHOP, BLACK};
    chessBoard->board[0][6] = (Square){KNIGHT, BLACK};
    chessBoard->board[0][7] = (Square){ROOK, BLACK};

    for (int i = 0; i < SIZE; i++) {
        chessBoard->board[1][i] = (Square){PAWN, BLACK};
        chessBoard->board[6][i] = (Square){PAWN, WHITE};
    }

    chessBoard->board[7][0] = (Square){ROOK, WHITE};
    chessBoard->board[7][1] = (Square){KNIGHT, WHITE};
    chessBoard->board[7][2] = (Square){BISHOP, WHITE};
    chessBoard->board[7][3] = (Square){QUEEN, WHITE};
    chessBoard->board[7][4] = (Square){KING, WHITE};
    chessBoard->board[7][5] = (Square){BISHOP, WHITE};
    chessBoard->board[7][6] = (Square){KNIGHT, WHITE};
    chessBoard->board[7][7] = (Square){ROOK, WHITE};
}

void printBoard(ChessBoard *chessBoard) {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            Square s = chessBoard->board[i][j];
            char pieceChar = ' ';
            if (s.piece != EMPTY) {
                switch (s.piece) {
                    case PAWN:   pieceChar = 'P'; break;
                    case KNIGHT: pieceChar = 'N'; break;
                    case BISHOP: pieceChar = 'B'; break;
                    case ROOK:   pieceChar = 'R'; break;
                    case QUEEN:  pieceChar = 'Q'; break;
                    case KING:   pieceChar = 'K'; break;
                    default: break;
                }
                if (s.color == BLACK) {
                    pieceChar = tolower(pieceChar);
                }
            }
            printf("%c ", pieceChar);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(ChessBoard *chessBoard, int fromRow, int fromCol, int toRow, int toCol) {
    // Simplified movement validation
    Square fromSquare = chessBoard->board[fromRow][fromCol];
    Square toSquare = chessBoard->board[toRow][toCol];

    // Check if moving to an empty square or capturing opponent's piece
    if (toSquare.piece == EMPTY || toSquare.color != fromSquare.color) {
        return true; // Accept the move for simplicity
    }
    return false;
}

void movePiece(ChessBoard *chessBoard, int fromRow, int fromCol, int toRow, int toCol) {
    if (isValidMove(chessBoard, fromRow, fromCol, toRow, toCol)) {
        chessBoard->board[toRow][toCol] = chessBoard->board[fromRow][fromCol];
        chessBoard->board[fromRow][fromCol] = (Square){EMPTY, 0};
    }
}

int evaluatePosition(ChessBoard *chessBoard) {
    int whiteScore = 0, blackScore = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            Square s = chessBoard->board[i][j];
            if (s.color == WHITE) {
                whiteScore += s.piece + 1; // Simple score assignment
            } else if (s.color == BLACK) {
                blackScore += s.piece + 1;
            }
        }
    }
    return whiteScore - blackScore;
}

void aiMove(ChessBoard *chessBoard) {
    // For simplicity, AI picks the first valid move it finds
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (chessBoard->board[i][j].color == WHITE) {
                for (int x = 0; x < SIZE; x++) {
                    for (int y = 0; y < SIZE; y++) {
                        if (isValidMove(chessBoard, i, j, x, y)) {
                            movePiece(chessBoard, i, j, x, y);
                            return; // AI makes one move
                        }
                    }
                }
            }
        }
    }
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    printBoard(&chessBoard);
    
    while (true) {
        aiMove(&chessBoard);
        printBoard(&chessBoard);
        // In a real game you'll want to add the player's move here
    }

    return 0;
}