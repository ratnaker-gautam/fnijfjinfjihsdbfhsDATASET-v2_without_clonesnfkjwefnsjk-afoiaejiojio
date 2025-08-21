//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_MOVES 50

typedef enum {
    EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessboard) {
    memset(chessboard->board, EMPTY, sizeof(chessboard->board));
    
    chessboard->board[0][0] = chessboard->board[0][7] = ROOK;
    chessboard->board[0][1] = chessboard->board[0][6] = KNIGHT;
    chessboard->board[0][2] = chessboard->board[0][5] = BISHOP;
    chessboard->board[0][3] = QUEEN;
    chessboard->board[0][4] = KING;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessboard->board[1][i] = PAWN;
    }

    // Set up the black pieces
    chessboard->board[7][0] = chessboard->board[7][7] = ROOK;
    chessboard->board[7][1] = chessboard->board[7][6] = KNIGHT;
    chessboard->board[7][2] = chessboard->board[7][5] = BISHOP;
    chessboard->board[7][3] = QUEEN;
    chessboard->board[7][4] = KING;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessboard->board[6][i] = PAWN;
    }
}

void printBoard(const ChessBoard *chessboard) {
    const char *pieceSymbols = ".PRNBQK";
    printf("  a b c d e f g h\n");
    
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", 8 - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            Piece piece = chessboard->board[row][col];
            printf("%c ", pieceSymbols[piece]);
        }
        printf("\n");
    }
}

bool isMoveValid(ChessBoard *chessboard, int fromRow, int fromCol, int toRow, int toCol) {
    // Basic validity check
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return false;
    }
    
    // For simplicity's sake, let's only ensure the target square is either empty or occupied by an enemy piece
    if (chessboard->board[toRow][toCol] == EMPTY || chessboard->board[toRow][toCol] > PAWN) {
        return true; 
    }
    
    return false;
}

void makeMove(ChessBoard *chessboard, int fromRow, int fromCol, int toRow, int toCol) {
    chessboard->board[toRow][toCol] = chessboard->board[fromRow][fromCol];
    chessboard->board[fromRow][fromCol] = EMPTY;
}

void playGame() {
    ChessBoard chessboard;
    initializeBoard(&chessboard);
    
    printBoard(&chessboard);
    
    while (true) {
        char move[5];
        printf("Enter your move (e.g., e2 e4) or 'exit' to quit: ");
        fgets(move, sizeof(move), stdin);
        
        if (strncmp(move, "exit", 4) == 0) {
            break;
        }

        int fromCol = move[0] - 'a';
        int fromRow = 8 - (move[1] - '0');
        int toCol = move[3] - 'a';
        int toRow = 8 - (move[4] - '0');

        if (isMoveValid(&chessboard, fromRow, fromCol, toRow, toCol)) {
            makeMove(&chessboard, fromRow, fromCol, toRow, toCol);
            printBoard(&chessboard);
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

int main() {
    playGame();
    return 0;
}