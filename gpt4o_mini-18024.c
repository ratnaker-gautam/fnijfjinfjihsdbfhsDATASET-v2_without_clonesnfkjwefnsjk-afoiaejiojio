//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

typedef struct {
    char board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    const char initBoard[SIZE][SIZE] = {
        { 'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R' },
        { 'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P' },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { 'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p' },
        { 'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r' }
    };
    
    memcpy(chessBoard->board, initBoard, SIZE * SIZE);
}

void printBoard(const ChessBoard *chessBoard) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
}

int isInsideBoard(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}

int isLegalMove(const ChessBoard *chessBoard, int startRow, int startCol, int endRow, int endCol) {
    char piece = chessBoard->board[startRow][startCol];
    
    if (piece == EMPTY) return 0; // start square is empty
    if (!isInsideBoard(endRow, endCol)) return 0; // move is out of bounds
    
    // Simple rule: no capturing own piece
    if ((piece >= 'A' && piece <= 'Z' && chessBoard->board[endRow][endCol] >= 'A' && chessBoard->board[endRow][endCol] <= 'Z') ||
        (piece >= 'a' && piece <= 'z' && chessBoard->board[endRow][endCol] >= 'a' && chessBoard->board[endRow][endCol] <= 'z')) {
        return 0; // Invalid move (capturing own piece)
    }
    
    // Additional checks for specific piece types can be added here
    return 1; // Move is legal based on simplified criteria
}

void makeMove(ChessBoard *chessBoard, int startRow, int startCol, int endRow, int endCol) {
    chessBoard->board[endRow][endCol] = chessBoard->board[startRow][startCol];
    chessBoard->board[startRow][startCol] = EMPTY;
}

void randomMove(ChessBoard *chessBoard, char color) {
    int startRow, startCol, endRow, endCol;
    
    do {
        startRow = rand() % SIZE;
        startCol = rand() % SIZE;
        endRow = rand() % SIZE;
        endCol = rand() % SIZE;
    } while (!isLegalMove(chessBoard, startRow, startCol, endRow, endCol));
    
    printf("AI moves from (%d, %d) to (%d, %d)\n", startRow, startCol, endRow, endCol);
    makeMove(chessBoard, startRow, startCol, endRow, endCol);
}

int main() {
    ChessBoard chessBoard;
    char currentPlayer = WHITE; // White starts
    
    initializeBoard(&chessBoard);
    
    while (1) {
        printBoard(&chessBoard);
        
        // Check for end game conditions can be added here
        
        if (currentPlayer == WHITE) {
            // Here you would typically get user input
            printf("White's turn. Enter move: ");
            // Sample input: a2 a3
            char move[5];
            scanf("%s", move);
            
            // Translate user input into row/col and validate
            int startRow = SIZE - (move[1] - '0') - 1;
            int startCol = move[0] - 'a';
            int endRow = SIZE - (move[4] - '0') - 1;
            int endCol = move[3] - 'a';
            
            if (isLegalMove(&chessBoard, startRow, startCol, endRow, endCol)) {
                makeMove(&chessBoard, startRow, startCol, endRow, endCol);
                currentPlayer = BLACK;
            } else {
                printf("Invalid move, try again.\n");
            }
        } else {
            randomMove(&chessBoard, BLACK);
            currentPlayer = WHITE;
        }
    }
    
    return 0;
}