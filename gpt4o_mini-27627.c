//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } PieceColor;

typedef struct {
    PieceType type;
    PieceColor color;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    memset(chessBoard->board, 0, sizeof(chessBoard->board));
    
    // Initialize Pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[1][i].type = PAWN;
        chessBoard->board[1][i].color = WHITE;
        chessBoard->board[6][i].type = PAWN;
        chessBoard->board[6][i].color = BLACK;
    }
    
    // Initialize other pieces for White
    chessBoard->board[0][0].type = ROOK; chessBoard->board[0][0].color = WHITE;
    chessBoard->board[0][1].type = KNIGHT; chessBoard->board[0][1].color = WHITE;
    chessBoard->board[0][2].type = BISHOP; chessBoard->board[0][2].color = WHITE;
    chessBoard->board[0][3].type = QUEEN; chessBoard->board[0][3].color = WHITE;
    chessBoard->board[0][4].type = KING; chessBoard->board[0][4].color = WHITE;
    chessBoard->board[0][5].type = BISHOP; chessBoard->board[0][5].color = WHITE;
    chessBoard->board[0][6].type = KNIGHT; chessBoard->board[0][6].color = WHITE;
    chessBoard->board[0][7].type = ROOK; chessBoard->board[0][7].color = WHITE;

    // Initialize other pieces for Black
    chessBoard->board[7][0].type = ROOK; chessBoard->board[7][0].color = BLACK;
    chessBoard->board[7][1].type = KNIGHT; chessBoard->board[7][1].color = BLACK;
    chessBoard->board[7][2].type = BISHOP; chessBoard->board[7][2].color = BLACK;
    chessBoard->board[7][3].type = QUEEN; chessBoard->board[7][3].color = BLACK;
    chessBoard->board[7][4].type = KING; chessBoard->board[7][4].color = BLACK;
    chessBoard->board[7][5].type = BISHOP; chessBoard->board[7][5].color = BLACK;
    chessBoard->board[7][6].type = KNIGHT; chessBoard->board[7][6].color = BLACK;
    chessBoard->board[7][7].type = ROOK; chessBoard->board[7][7].color = BLACK;
}

void printBoard(const ChessBoard *chessBoard) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = chessBoard->board[i][j];
            if (piece.type == EMPTY) {
                printf(". ");
            } else {
                char pieceChar;
                switch (piece.type) {
                    case PAWN: pieceChar = 'P'; break;
                    case ROOK: pieceChar = 'R'; break;
                    case KNIGHT: pieceChar = 'N'; break;
                    case BISHOP: pieceChar = 'B'; break;
                    case QUEEN: pieceChar = 'Q'; break;
                    case KING: pieceChar = 'K'; break;
                    default: pieceChar = ' '; break;
                }
                if (piece.color == BLACK) {
                    pieceChar += 32; // convert to lowercase
                }
                printf("%c ", pieceChar);
            }
        }
        printf("\n");
    }
}

int isMoveValid(const ChessBoard *chessBoard, int srcX, int srcY, int destX, int destY) {
    if (srcX < 0 || srcX >= BOARD_SIZE || srcY < 0 || srcY >= BOARD_SIZE ||
        destX < 0 || destX >= BOARD_SIZE || destY < 0 || destY >= BOARD_SIZE) {
        return 0;  // Invalid move outside the board
    }
    Piece srcPiece = chessBoard->board[srcX][srcY];
    Piece destPiece = chessBoard->board[destX][destY];
    if (srcPiece.type == EMPTY || (srcPiece.color == destPiece.color)) {
        return 0;  // Invalid move on empty square or capturing own piece
    }
    // Placeholder for further movement checks based on piece type (simplified)
    return 1;  // Valid move for simplicity
}

void movePiece(ChessBoard *chessBoard, int srcX, int srcY, int destX, int destY) {
    if (isMoveValid(chessBoard, srcX, srcY, destX, destY)) {
        chessBoard->board[destX][destY] = chessBoard->board[srcX][srcY];
        chessBoard->board[srcX][srcY].type = EMPTY;
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    char input[10];
    while (1) {
        printBoard(&chessBoard);
        printf("Enter your move (e.g., e2 e4) or 'exit': ");
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }
        
        int srcX = 8 - (input[1] - '0'); // convert to 0-indexed
        int srcY = input[0] - 'a';
        int destX = 8 - (input[4] - '0'); // convert to 0-indexed
        int destY = input[3] - 'a';

        movePiece(&chessBoard, srcX, srcY, destX, destY);
    }
    return 0;
}