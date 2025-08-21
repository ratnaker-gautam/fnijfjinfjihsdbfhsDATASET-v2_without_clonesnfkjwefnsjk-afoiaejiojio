//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } CellType;

typedef struct {
    CellType board[SIZE][SIZE];
} GameState;

void initializeBoard(GameState *game) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if ((row + col) % 2 == 1) {
                if (row < 3) {
                    game->board[row][col] = PLAYER1; // Player 1 pieces
                } else if (row > 4) {
                    game->board[row][col] = PLAYER2; // Player 2 pieces
                } else {
                    game->board[row][col] = EMPTY; // Empty
                }
            } else {
                game->board[row][col] = EMPTY; // Empty
            }
        }
    }
}

void printBoard(const GameState *game) {
    printf("  A B C D E F G H\n");
    for (int row = 0; row < SIZE; row++) {
        printf("%d ", row + 1);
        for (int col = 0; col < SIZE; col++) {
            switch (game->board[row][col]) {
                case EMPTY: 
                    printf(". ");
                    break;
                case PLAYER1: 
                    printf("X ");
                    break;
                case PLAYER2: 
                    printf("O ");
                    break;
            }
        }
        printf("\n");
    }
}

bool isValidMove(const GameState *game, int startRow, int startCol, int endRow, int endCol, CellType player) {
    // Check if within bounds and target cell is empty
    if (endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE)
        return false;
    if (game->board[endRow][endCol] != EMPTY)
        return false;

    // Check for a valid diagonal move
    if (player == PLAYER1 && endRow - startRow == 1 && abs(endCol - startCol) == 1)
        return true;
    if (player == PLAYER2 && endRow - startRow == -1 && abs(endCol - startCol) == 1)
        return true;

    // Check for capturing opponent's piece
    if ((player == PLAYER1 && endRow - startRow == 2 && abs(endCol - startCol) == 2) ||
        (player == PLAYER2 && endRow - startRow == -2 && abs(endCol - startCol) == 2)) {
        
        int middleRow = (startRow + endRow) / 2;
        int middleCol = (startCol + endCol) / 2;
        
        return game->board[middleRow][middleCol] == (player == PLAYER1 ? PLAYER2 : PLAYER1);
    }
    
    return false;
}

void makeMove(GameState *game, int startRow, int startCol, int endRow, int endCol) {
    CellType player = game->board[startRow][startCol];
    game->board[endRow][endCol] = player;
    game->board[startRow][startCol] = EMPTY;

    // Check for capturing
    if (abs(endRow - startRow) == 2) {
        int middleRow = (startRow + endRow) / 2;
        int middleCol = (startCol + endCol) / 2;
        game->board[middleRow][middleCol] = EMPTY; // Remove captured piece
    }
}

bool checkWin(const GameState *game, CellType player) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (game->board[row][col] == player) {
                return false; // If found player's piece, they haven't lost
            }
        }
    }
    return true; // No pieces left, player has lost
}

int main() {
    GameState game;
    initializeBoard(&game);
    
    CellType currentTurn = PLAYER1;
    while (true) {
        printBoard(&game);

        printf("Player %d's turn. Enter move (example: A3 B4): ", (currentTurn == PLAYER1) ? 1 : 2);
        char start[3], end[3];
        scanf("%s %s", start, end);

        int startRow = start[1] - '1';
        int startCol = start[0] - 'A';
        int endRow = end[1] - '1';
        int endCol = end[0] - 'A';

        if (isValidMove(&game, startRow, startCol, endRow, endCol, currentTurn)) {
            makeMove(&game, startRow, startCol, endRow, endCol);
            if (checkWin(&game, currentTurn == PLAYER1 ? PLAYER2 : PLAYER1)) {
                printf("Player %d wins!\n", (currentTurn == PLAYER1) ? 1 : 2);
                break;
            }
            currentTurn = (currentTurn == PLAYER1) ? PLAYER2 : PLAYER1; // Switch turn
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    
    return 0;
}