//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    char currentPlayer;
} Game;

void initializeBoard(Game* game) {
    // Clear the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = ' ';
        }
    }

    // Initialize player pieces
    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            game->board[i][j] = 'X'; // Player 1 pieces
        }
    }

    for (int i = 5; i < SIZE; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            game->board[i][j] = 'O'; // Player 2 pieces
        }
    }
}

void printBoard(Game* game) {
    printf("   A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(Game* game, int fromRow, int fromCol, int toRow, int toCol) {
    char currentPiece = game->board[fromRow][fromCol];
    char targetPiece = game->board[toRow][toCol];
    
    if (currentPiece == ' ' || (targetPiece != ' ' && targetPiece != 'X' && targetPiece != 'O')) {
        return 0; // Invalid move
    }

    // Normal move
    if (abs(fromRow - toRow) == 1 && abs(fromCol - toCol) == 1 && targetPiece == ' ') {
        return 1;
    }

    // Capture move
    if (abs(fromRow - toRow) == 2 && abs(fromCol - toCol) == 2) {
        int middleRow = (fromRow + toRow) / 2;
        int middleCol = (fromCol + toCol) / 2;
        if (game->board[middleRow][middleCol] != ' ' && 
            game->board[middleRow][middleCol] != currentPiece) {
            return 1; // Valid capture move
        }
    }

    return 0; // Invalid move
}

void makeMove(Game* game, int fromRow, int fromCol, int toRow, int toCol) {
    char currentPiece = game->board[fromRow][fromCol];
    game->board[toRow][toCol] = currentPiece; // Move the piece
    game->board[fromRow][fromCol] = ' '; // Clear the old position

    // Check for capture
    if (abs(fromRow - toRow) == 2 && abs(fromCol - toCol) == 2) {
        int middleRow = (fromRow + toRow) / 2;
        int middleCol = (fromCol + toCol) / 2;
        game->board[middleRow][middleCol] = ' '; // Remove the captured piece
    }
}

void switchPlayer(Game* game) {
    game->currentPlayer = (game->currentPlayer == 'X') ? 'O' : 'X';
}

void getMoveFromPlayer(Game* game) {
    char startCol, endCol;
    int startRow, endRow;

    printf("Player %c, enter your move (e.g. A3 B4): ", game->currentPlayer);
    scanf(" %c%d %c%d", &startCol, &startRow, &endCol, &endRow);

    // Convert input to board indices
    startRow = SIZE - startRow; // Convert to array index
    endRow = SIZE - endRow;
    startCol = startCol - 'A'; // Convert to array index
    endCol = endCol - 'A';

    if (isValidMove(game, startRow, startCol, endRow, endCol)) {
        makeMove(game, startRow, startCol, endRow, endCol);
    } else {
        printf("Invalid move. Try again.\n");
        getMoveFromPlayer(game); // Recursive call to get a new move
    }
}

int main() {
    Game game;
    game.currentPlayer = 'X'; // Player 1 starts

    initializeBoard(&game);
    
    while (1) {
        printBoard(&game);
        getMoveFromPlayer(&game);
        switchPlayer(&game);
    }

    return 0;
}