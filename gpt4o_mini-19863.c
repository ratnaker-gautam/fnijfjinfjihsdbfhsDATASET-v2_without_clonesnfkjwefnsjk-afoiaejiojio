//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '
#define PAWN 'P'
#define ROOK 'R'
#define KNIGHT 'N'
#define BISHOP 'B'
#define QUEEN 'Q'
#define KING 'K'

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initBoard(ChessBoard *cb) {
    const char *initialSetup[] = {
        "RNBQKBNR",
        "PPPPPPPP",
        "        ",
        "        ",
        "        ",
        "        ",
        "pppppppp",
        "rnbqkbnr"
    };

    for (int i = 0; i < SIZE; i++) {
        strcpy(cb->board[i], initialSetup[i]);
    }
}

void printBoard(const ChessBoard *cb) {
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", cb->board[i][j] == EMPTY ? '.' : cb->board[i][j]);
        }
        printf("\n");
    }
    printf("   a b c d e f g h\n");
}

int isMoveValid(const ChessBoard *cb, int startX, int startY, int endX, int endY) {
    // Basic validation: check if the target square is empty or contains the opponent's piece
    char piece = cb->board[startX][startY];
    if (piece == EMPTY || (cb->board[endX][endY] != EMPTY && 
        ((piece >= 'A' && cb->board[endX][endY] >= 'A') || (piece <= 'Z' && cb->board[endX][endY] <= 'Z')))) {
        return 0;
    }
    return 1; // More complex rules would need to be added for full validity
}

void makeMove(ChessBoard *cb, int startX, int startY, int endX, int endY) {
    if (isMoveValid(cb, startX, startY, endX, endY)) {
        cb->board[endX][endY] = cb->board[startX][startY];
        cb->board[startX][startY] = EMPTY;
    } else {
        printf("Invalid move!\n");
    }
}

void simpleAI(ChessBoard *cb) {
    // A simple AI that randomly picks a valid move
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (cb->board[i][j] >= 'a' && cb->board[i][j] <= 'z') { // AI plays black pieces
                int endX = rand() % SIZE;
                int endY = rand() % SIZE;
                if (isMoveValid(cb, i, j, endX, endY)) {
                    makeMove(cb, i, j, endX, endY);
                    return; // Make one move and return
                }
            }
        }
    }
}

int main() {
    ChessBoard chessBoard;
    srand(time(NULL));
    initBoard(&chessBoard);
    
    while (1) {
        printBoard(&chessBoard);

        // Player's turn
        printf("Enter your move (e.g., e2 e4): ");
        char move[5];
        fgets(move, sizeof(move), stdin);
        
        int startX = move[1] - '1';
        int startY = move[0] - 'a';
        int endX = move[4] - '1';
        int endY = move[3] - 'a';
        
        makeMove(&chessBoard, startX, startY, endX, endY);
        
        // AI's turn
        simpleAI(&chessBoard);
    }

    return 0;
}