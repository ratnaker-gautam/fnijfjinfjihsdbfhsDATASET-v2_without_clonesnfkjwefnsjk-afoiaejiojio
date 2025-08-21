//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char currentPlayer;
} GameState;

void initializeBoard(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    game->board[i][j] = 'b'; // black pieces
                } else if (i > 4) {
                    game->board[i][j] = 'r'; // red pieces
                } else {
                    game->board[i][j] = ' ';
                }
            } else {
                game->board[i][j] = ' '; // empty squares
            }
        }
    }
    game->currentPlayer = 'r'; // red starts
}

void printBoard(GameState *game) {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(GameState *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) return 0;
    if (game->board[toRow][toCol] != ' ') return 0; // Target square must be empty

    int direction = (game->currentPlayer == 'r') ? 1 : -1;
    
    // Check for normal moves
    if (toRow == fromRow + direction && (toCol == fromCol - 1 || toCol == fromCol + 1)) {
        return 1; // Normal move
    }

    // Check for captures
    if (toRow == fromRow + 2 * direction) {
        if (toCol == fromCol - 2 && game->board[fromRow + direction][fromCol - 1] != ' ' &&
            game->board[fromRow + direction][fromCol - 1] != game->currentPlayer) {
            return 1; // Capture to the left
        }
        if (toCol == fromCol + 2 && game->board[fromRow + direction][fromCol + 1] != ' ' &&
            game->board[fromRow + direction][fromCol + 1] != game->currentPlayer) {
            return 1; // Capture to the right
        }
    }
    
    return 0;
}

void makeMove(GameState *game, int fromRow, int fromCol, int toRow, int toCol) {
    // Move piece to new location
    game->board[toRow][toCol] = game->board[fromRow][fromCol];
    game->board[fromRow][fromCol] = ' ';
    
    // Check for capture and remove
    int direction = (game->currentPlayer == 'r') ? 1 : -1;
    if (toRow == fromRow + 2 * direction) {
        if (toCol == fromCol - 2) {
            game->board[fromRow + direction][fromCol - 1] = ' '; // Remove captured piece
        } else if (toCol == fromCol + 2) {
            game->board[fromRow + direction][fromCol + 1] = ' '; // Remove captured piece
        }
    }
}

void switchPlayer(GameState *game) {
    game->currentPlayer = (game->currentPlayer == 'r') ? 'b' : 'r';
}

int main() {
    GameState game;
    initializeBoard(&game);
    
    int fromRow, fromCol, toRow, toCol;
    char fromColChar, toColChar;

    while (1) {
        printBoard(&game);
        
        printf("Player %c's turn. Enter your move (e.g., A3 B4): ", game.currentPlayer);
        scanf(" %c%d %c%d", &fromColChar, &fromRow, &toColChar, &toRow);

        fromCol = fromColChar - 'A';
        fromRow = BOARD_SIZE - fromRow;
        toCol = toColChar - 'A';
        toRow = BOARD_SIZE - toRow;

        if (isValidMove(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
            switchPlayer(&game);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    
    return 0;
}