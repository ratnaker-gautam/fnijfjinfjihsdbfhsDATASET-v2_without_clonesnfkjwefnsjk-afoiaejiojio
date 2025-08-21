//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

char board[BOARD_SIZE][BOARD_SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
int isValidMove(int startRow, int startCol, int endRow, int endCol);
void movePiece(int startRow, int startCol, int endRow, int endCol);
void aiMove();
int isGameOver();

int main() {
    initializeBoard();
    
    while (!isGameOver()) {
        printBoard();
        
        int startRow, startCol, endRow, endCol; 
        printf("Enter your move (e.g., 0 1 0 3 to move from (0,1) to (0,3)): ");
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);
        
        if (isValidMove(startRow, startCol, endRow, endCol)) {
            movePiece(startRow, startCol, endRow, endCol);
            aiMove();
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    
    printf("Game Over!\n");
    return 0;
}

void initializeBoard() {
    // Setting up a simple chess board with pawns and pieces
    char initial[8][8] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    memcpy(board, initial, sizeof(initial));
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(int startRow, int startCol, int endRow, int endCol) {
    // Validate boundary conditions
    if (startRow < 0 || startRow >= BOARD_SIZE || 
        startCol < 0 || startCol >= BOARD_SIZE ||
        endRow < 0 || endRow >= BOARD_SIZE || 
        endCol < 0 || endCol >= BOARD_SIZE) {
        return 0;
    }
    
    // Simple logic: can only move to an empty square or capture an opponent's piece
    char piece = board[startRow][startCol];
    char target = board[endRow][endCol];
    
    if (piece == ' ' || (piece < 'a' && target != ' ' && target > 'a') || (piece > 'A' && target != ' ' && target < 'a')) {
        return 0;
    }
    
    return 1; 
}

void movePiece(int startRow, int startCol, int endRow, int endCol) {
    board[endRow][endCol] = board[startRow][startCol];
    board[startRow][startCol] = ' ';
}

void aiMove() {
    // Naive AI to make a random valid move; can be improved!
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] != ' ' && board[i][j] > 'a') { // AI move (lowercase pieces)
                for (int new_row = 0; new_row < BOARD_SIZE; new_row++) {
                    for (int new_col = 0; new_col < BOARD_SIZE; new_col++) {
                        if (isValidMove(i, j, new_row, new_col)) {
                            movePiece(i, j, new_row, new_col);
                            printf("AI moved from (%d, %d) to (%d, %d)\n", i, j, new_row, new_col);
                            return; // AI makes only one move
                        }
                    }
                }
            }
        }
    }
}

int isGameOver() {
    // For simplicity, this function will always return 0 (game ongoing)
    return 0; // Implementing checks for checkmate/stalemate is an extension.
}