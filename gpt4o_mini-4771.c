//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 100

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    memset(chessBoard->board, 0, sizeof(chessBoard->board));

    // Setup Pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[1][i].type = PAWN;
        chessBoard->board[1][i].color = WHITE;
        chessBoard->board[6][i].type = PAWN;
        chessBoard->board[6][i].color = BLACK;
    }

    // Setup Rooks
    chessBoard->board[0][0] = (Piece){ROOK, WHITE};
    chessBoard->board[0][7] = (Piece){ROOK, WHITE};
    chessBoard->board[7][0] = (Piece){ROOK, BLACK};
    chessBoard->board[7][7] = (Piece){ROOK, BLACK};

    // Setup Knights
    chessBoard->board[0][1] = (Piece){KNIGHT, WHITE};
    chessBoard->board[0][6] = (Piece){KNIGHT, WHITE};
    chessBoard->board[7][1] = (Piece){KNIGHT, BLACK};
    chessBoard->board[7][6] = (Piece){KNIGHT, BLACK};

    // Setup Bishops
    chessBoard->board[0][2] = (Piece){BISHOP, WHITE};
    chessBoard->board[0][5] = (Piece){BISHOP, WHITE};
    chessBoard->board[7][2] = (Piece){BISHOP, BLACK};
    chessBoard->board[7][5] = (Piece){BISHOP, BLACK};

    // Setup Queens and Kings
    chessBoard->board[0][3] = (Piece){QUEEN, WHITE};
    chessBoard->board[0][4] = (Piece){KING, WHITE};
    chessBoard->board[7][3] = (Piece){QUEEN, BLACK};
    chessBoard->board[7][4] = (Piece){KING, BLACK};
}

void printBoard(const ChessBoard *chessBoard) {
    for (int r = BOARD_SIZE - 1; r >= 0; r--) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            Piece piece = chessBoard->board[r][c];
            switch (piece.type) {
                case PAWN: printf("%c ", piece.color == WHITE ? 'P' : 'p'); break;
                case ROOK: printf("%c ", piece.color == WHITE ? 'R' : 'r'); break;
                case KNIGHT: printf("%c ", piece.color == WHITE ? 'N' : 'n'); break;
                case BISHOP: printf("%c ", piece.color == WHITE ? 'B' : 'b'); break;
                case QUEEN: printf("%c ", piece.color == WHITE ? 'Q' : 'q'); break;
                case KING: printf("%c ", piece.color == WHITE ? 'K' : 'k'); break;
                default: printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int isMoveValid(const ChessBoard *chessBoard, int fromRow, int fromCol, int toRow, int toCol) {
    Piece piece = chessBoard->board[fromRow][fromCol];
    if (piece.type == EMPTY) return 0;

    // Very simple validation: only checks if the destination is empty or has opponent's piece
    if (chessBoard->board[toRow][toCol].color == piece.color) return 0;
    return 1;
}

void makeMove(ChessBoard *chessBoard, int fromRow, int fromCol, int toRow, int toCol) {
    if (isMoveValid(chessBoard, fromRow, fromCol, toRow, toCol)) {
        chessBoard->board[toRow][toCol] = chessBoard->board[fromRow][fromCol];
        chessBoard->board[fromRow][fromCol] = (Piece){EMPTY, WHITE};
        printf("Moved piece from [%d,%d] to [%d,%d]\n", fromRow, fromCol, toRow, toCol);
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    
    char command[100];
    while (1) {
        printBoard(&chessBoard);
        printf("Enter your move (e.g. e2 e4): ");
        fgets(command, sizeof(command), stdin);

        int fromRow = 1, fromCol = 4;  // Map 'e2' to (1,4)
        int toRow = 3, toCol = 4;      // Map 'e4' to (3,4)

        // Convert user input to actual coordinates could be implemented
        // For simplicity, I'm hardcoding here.
        
        makeMove(&chessBoard, fromRow, fromCol, toRow, toCol);
    }
    return 0;
}