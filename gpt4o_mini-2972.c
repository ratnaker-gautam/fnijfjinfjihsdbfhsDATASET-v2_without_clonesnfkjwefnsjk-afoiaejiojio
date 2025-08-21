//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Player;

typedef struct {
    PieceType type;
    Player player;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initBoard(ChessBoard *chessBoard) {
    memset(chessBoard->board, 0, sizeof(chessBoard->board));
    
    // Setup pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[1][i] = (Piece){PAWN, WHITE};
        chessBoard->board[6][i] = (Piece){PAWN, BLACK};
    }
    
    // Setup other pieces
    PieceType startingPositions[] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[0][i] = (Piece){startingPositions[i], WHITE};
        chessBoard->board[7][i] = (Piece){startingPositions[i], BLACK};
    }
}

void printBoard(const ChessBoard *chessBoard) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = chessBoard->board[i][j];
            char symbol = ' ';
            switch (piece.type) {
                case PAWN: symbol = (piece.player == WHITE) ? 'P' : 'p'; break;
                case KNIGHT: symbol = (piece.player == WHITE) ? 'N' : 'n'; break;
                case BISHOP: symbol = (piece.player == WHITE) ? 'B' : 'b'; break;
                case ROOK: symbol = (piece.player == WHITE) ? 'R' : 'r'; break;
                case QUEEN: symbol = (piece.player == WHITE) ? 'Q' : 'q'; break;
                case KING: symbol = (piece.player == WHITE) ? 'K' : 'k'; break;
                default: break;
            }
            printf("%c ", symbol);
        }
        printf("\n");
    }
    printf("\n");
}

bool movePiece(ChessBoard *chessBoard, int startX, int startY, int endX, int endY) {
    if (chessBoard->board[startY][startX].type == EMPTY) {
        printf("No piece to move.\n");
        return false;
    }
    // For simplification, we'll skip over actual rule checking.
    chessBoard->board[endY][endX] = chessBoard->board[startY][startX];
    chessBoard->board[startY][startX] = (Piece){EMPTY, WHITE};
    return true;
}

int main() {
    ChessBoard chessBoard;
    initBoard(&chessBoard);
    
    printBoard(&chessBoard);
    
    while (true) {
        char command[50];
        printf("Enter move (e.g., 'e2 e4') or 'exit' to quit: ");
        fgets(command, sizeof(command), stdin);
        
        if (strcmp(command, "exit\n") == 0) {
            break;
        }
        
        int startX = command[0] - 'a';
        int startY = command[1] - '1';
        int endX = command[3] - 'a';
        int endY = command[4] - '1';
        
        if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
            endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
            printf("Invalid move coordinates!\n");
            continue;
        }
        
        if (movePiece(&chessBoard, startX, startY, endX, endY)) {
            printBoard(&chessBoard);
        }
    }
    
    return 0;
}