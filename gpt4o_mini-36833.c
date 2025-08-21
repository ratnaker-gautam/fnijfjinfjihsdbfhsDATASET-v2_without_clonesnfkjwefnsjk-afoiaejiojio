//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8 // Define the size of the board
#define EMPTY ' '

typedef struct {
    char board[SIZE][SIZE];
    char currentPlayer;
} Game;

void initializeBoard(Game *game);
void printBoard(Game *game);
int movePiece(Game *game, int startX, int startY, int endX, int endY);
int isValidMove(Game *game, int startX, int startY, int endX, int endY);
int isCaptureMove(Game *game, int startX, int startY, int endX, int endY);
void switchPlayer(Game *game);
int isGameOver(Game *game);

int main() {
    Game game;
    initializeBoard(&game);
    
    while (!isGameOver(&game)) {
        printBoard(&game);
        int startX, startY, endX, endY;
        
        printf("Current player: %c, enter move (startX startY endX endY): ", game.currentPlayer);
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
        
        if (movePiece(&game, startX, startY, endX, endY)) {
            switchPlayer(&game);
        } else {
            printf("Invalid move, please try again.\n");
        }
    }
    
    printf("Game over! Player %c wins!\n", game.currentPlayer == 'X' ? 'O' : 'X');
    return 0;
}

void initializeBoard(Game *game) {
    // Initialize the empty board and set the players
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) {
                game->board[i][j] = 'X'; // Player 1 pieces
            } else if ((i + j) % 2 != 0 && i > 4) {
                game->board[i][j] = 'O'; // Player 2 pieces
            } else {
                game->board[i][j] = EMPTY; // Empty squares
            }
        }
    }
    game->currentPlayer = 'X'; // Set the first player
}

void printBoard(Game *game) {
    // Print the current state of the board
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int movePiece(Game *game, int startX, int startY, int endX, int endY) {
    // Validate and make the move if possible
    if (isValidMove(game, startX, startY, endX, endY)) {
        game->board[endX][endY] = game->board[startX][startY]; // Move the piece
        game->board[startX][startY] = EMPTY; // Empty the starting position
        return 1; // Move successful
    }
    return 0; // Move failed
}

int isValidMove(Game *game, int startX, int startY, int endX, int endY) {
    // Validate the coordinates and the move legality
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE
        || endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return 0; // Out of bounds
    }
    
    if (game->board[startX][startY] != game->currentPlayer) {
        return 0; // Not the current player's piece
    }

    if (game->board[endX][endY] != EMPTY) {
        return 0; // Target square not empty
    }

    if (abs(endX - startX) == 1 && abs(endY - startY) == 1) {
        return 1; // Regular move (non-capture)
    }
    
    if (isCaptureMove(game, startX, startY, endX, endY)) {
        return 1; // Capture move is valid
    }
    
    return 0; // Move is invalid
}

int isCaptureMove(Game *game, int startX, int startY, int endX, int endY) {
    // Validate a capture move
    int midX = (startX + endX) / 2;
    int midY = (startY + endY) / 2;
    if (game->board[midX][midY] != EMPTY &&
        game->board[midX][midY] != game->currentPlayer) {
        return 1; // Valid capture move
    }
    return 0; // Invalid capture
}

void switchPlayer(Game *game) {
    // Switch between players
    if (game->currentPlayer == 'X') {
        game->currentPlayer = 'O';
    } else {
        game->currentPlayer = 'X';
    }
}

int isGameOver(Game *game) {
    // Check if any player has pieces left
    int hasX = 0, hasO = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == 'X') {
                hasX = 1;
            } else if (game->board[i][j] == 'O') {
                hasO = 1;
            }
        }
    }
    return !(hasX && hasO); // Returns 1 if no players left
}