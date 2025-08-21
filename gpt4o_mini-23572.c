//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8
#define MAX_MOVES 128

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef struct {
    Piece board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    memset(chessBoard->board, 0, sizeof(chessBoard->board));
    
    // Set up Pawns
    for (int i = 0; i < SIZE; i++) {
        chessBoard->board[1][i] = (Piece){PAWN, WHITE};
        chessBoard->board[6][i] = (Piece){PAWN, BLACK};
    }
    
    // Set up Rooks
    chessBoard->board[0][0] = chessBoard->board[0][7] = (Piece){ROOK, WHITE};
    chessBoard->board[7][0] = chessBoard->board[7][7] = (Piece){ROOK, BLACK};
    
    // Set up Knights
    chessBoard->board[0][1] = chessBoard->board[0][6] = (Piece){KNIGHT, WHITE};
    chessBoard->board[7][1] = chessBoard->board[7][6] = (Piece){KNIGHT, BLACK};
    
    // Set up Bishops
    chessBoard->board[0][2] = chessBoard->board[0][5] = (Piece){BISHOP, WHITE};
    chessBoard->board[7][2] = chessBoard->board[7][5] = (Piece){BISHOP, BLACK};
    
    // Set up Queens
    chessBoard->board[0][3] = (Piece){QUEEN, WHITE};
    chessBoard->board[7][3] = (Piece){QUEEN, BLACK};
    
    // Set up Kings
    chessBoard->board[0][4] = (Piece){KING, WHITE};
    chessBoard->board[7][4] = (Piece){KING, BLACK};
}

void printBoard(const ChessBoard *chessBoard) {
    for (int r = SIZE - 1; r >= 0; r--) {
        for (int c = 0; c < SIZE; c++) {
            Piece piece = chessBoard->board[r][c];
            char representation = '.';
            switch (piece.type) {
                case PAWN: representation = 'P'; break;
                case KNIGHT: representation = 'N'; break;
                case BISHOP: representation = 'B'; break;
                case ROOK: representation = 'R'; break;
                case QUEEN: representation = 'Q'; break;
                case KING: representation = 'K'; break;
                default: break;
            }
            if (piece.color == BLACK) {
                representation = tolower(representation);
            }
            printf("%c ", representation);
        }
        printf("\n");
    }
    printf("\n");
}

bool isMoveValid(const ChessBoard *chessBoard, int fromRow, int fromCol, int toRow, int toCol, Color playerColor) {
    // Basic validation: Check if the destination is within bounds
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) return false;

    Piece fromPiece = chessBoard->board[fromRow][fromCol];
    Piece toPiece = chessBoard->board[toRow][toCol];

    // Check if moving own piece
    if (fromPiece.color != playerColor) return false;

    // Simple validation to prevent moving to own piece's square
    if (toPiece.color == playerColor) return false;

    // Further rules based on piece type can be implemented here

    return true;
}

void makeMove(ChessBoard *chessBoard, int fromRow, int fromCol, int toRow, int toCol) {
    chessBoard->board[toRow][toCol] = chessBoard->board[fromRow][fromCol];
    chessBoard->board[fromRow][fromCol] = (Piece){EMPTY, WHITE};  // Empty piece after move
}

void playGame() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    printBoard(&chessBoard);

    Color currentPlayer = WHITE;
    while (true) {
        int fromRow, fromCol, toRow, toCol;
        printf("Player %s, enter your move (fromRow fromCol toRow toCol): ", currentPlayer == WHITE ? "White" : "Black");
        if (scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol) != 4) {
            printf("Invalid input. Please enter four integers.\n");
            continue;
        }

        if (isMoveValid(&chessBoard, fromRow, fromCol, toRow, toCol, currentPlayer)) {
            makeMove(&chessBoard, fromRow, fromCol, toRow, toCol);
            printBoard(&chessBoard);
            currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE;  // Switch player
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int main(int argc, char *argv[]) {
    playGame();
    return 0;
}