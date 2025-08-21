//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    bool isRedTurn;
} Game;

void initializeBoard(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    game->board[i][j] = 'r'; // Red pieces
                } else if (i > 4) {
                    game->board[i][j] = 'b'; // Black pieces
                } else {
                    game->board[i][j] = '.'; // Empty square
                }
            } else {
                game->board[i][j] = ' ';
            }
        }
    }
    game->isRedTurn = true;
}

void printBoard(const Game *game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    char piece = game->board[fromRow][fromCol];
    
    if ((fromRow < 0 || fromRow >= BOARD_SIZE) || 
        (fromCol < 0 || fromCol >= BOARD_SIZE) || 
        (toRow < 0 || toRow >= BOARD_SIZE) || 
        (toCol < 0 || toCol >= BOARD_SIZE)) {
        return false; // Out of bounds
    }

    if (game->board[toRow][toCol] != '.') {
        return false; // Destination must be empty
    }

    int direction = game->isRedTurn ? 1 : -1;
    if (piece == 'r' || piece == 'R') {
        // Regular Red piece moves
        if (toRow - fromRow == direction && abs(toCol - fromCol) == 1) {
            return true; // Move diagonally forward
        }
    } else if (piece == 'b' || piece == 'B') {
        // Regular Black piece moves
        if (toRow - fromRow == -direction && abs(toCol - fromCol) == 1) {
            return true; // Move diagonally forward
        }
    }
    return false; // Invalid move
}

void makeMove(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    game->board[toRow][toCol] = game->board[fromRow][fromCol];
    game->board[fromRow][fromCol] = '.';
    game->isRedTurn = !game->isRedTurn; // Toggle turn
}

bool isGameOver(const Game *game) {
    bool redAvailable = false;
    bool blackAvailable = false;
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == 'r' || game->board[i][j] == 'R') {
                redAvailable = true;
            }
            if (game->board[i][j] == 'b' || game->board[i][j] == 'B') {
                blackAvailable = true;
            }
        }
    }
    return !(redAvailable && blackAvailable);
}

int main() {
    Game game;
    initializeBoard(&game);
    
    while (!isGameOver(&game)) {
        printBoard(&game);
        printf("Turn: %s\n", game.isRedTurn ? "Red" : "Black");
        
        char fromColChar, toColChar;
        int fromRow, toRow;
        printf("Enter your move (e.g., A3 B4): ");
        scanf(" %c%d %c%d", &fromColChar, &fromRow, &toColChar, &toRow);
        
        int fromCol = fromColChar - 'A';
        int toCol = toColChar - 'A';
        fromRow = BOARD_SIZE - fromRow;
        toRow = BOARD_SIZE - toRow;

        if (isValidMove(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
        } else {
            printf("Invalid move, try again.\n");
        }
    }
    
    printf("Game Over! ");
    printf("%s wins!\n", game.isRedTurn ? "Black" : "Red");
    return 0;
}