//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

typedef struct {
    int x;
    int y;
} Move;

void initializeBoard(ChessBoard *chessBoard) {
    const char *initialLayout[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(chessBoard->board[i], initialLayout[i], BOARD_SIZE);
    }
}

void printBoard(const ChessBoard *chessBoard) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(ChessBoard *chessBoard, Move move) {
    // This function will only check if the move is within bounds for simplicity.
    return (move.x >= 0 && move.x < BOARD_SIZE && move.y >= 0 && move.y < BOARD_SIZE);
}

void makeMove(ChessBoard *chessBoard, Move move, char piece) {
    if (isMoveValid(chessBoard, move)) {
        chessBoard->board[move.x][move.y] = piece;
    }
}

int randomMove(Move *move) {
    move->x = rand() % BOARD_SIZE;
    move->y = rand() % BOARD_SIZE;
    return 0;
}

void countPieceStats(const ChessBoard *chessBoard, int *whitePieces, int *blackPieces) {
    *whitePieces = *blackPieces = 0;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chessBoard->board[i][j] >= 'A' && chessBoard->board[i][j] <= 'Z') {
                (*whitePieces)++;
            } else if (chessBoard->board[i][j] >= 'a' && chessBoard->board[i][j] <= 'z') {
                (*blackPieces)++;
            }
        }
    }
}

void playGame(ChessBoard *chessBoard) {
    Move move;
    char currentPiece;
    int turns = 0;
    int whitePieces = 0, blackPieces = 0;

    while (turns < 50) { // Limit turns to avoid infinite loop for simplicity
        if (turns % 2 == 0) { // White's turn
            currentPiece = 'P'; // Simplified to just use pawns
        } else { // Black's turn
            currentPiece = 'p';
        }
        
        randomMove(&move);

        if (isMoveValid(chessBoard, move)) {
            makeMove(chessBoard, move, currentPiece);
            turns++;
        }

        countPieceStats(chessBoard, &whitePieces, &blackPieces);
        
        printf("Turn: %d\n", turns);
        printBoard(chessBoard);
        printf("White Pieces: %d, Black Pieces: %d\n\n", whitePieces, blackPieces);
    }
}

int main() {
    srand(time(NULL));
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    
    printf("Initial chess board:\n");
    printBoard(&chessBoard);
    
    playGame(&chessBoard);
    
    return 0;
}