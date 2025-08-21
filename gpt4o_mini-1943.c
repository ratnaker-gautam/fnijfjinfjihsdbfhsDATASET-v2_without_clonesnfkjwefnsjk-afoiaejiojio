//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;
typedef enum { FALSE, TRUE } bool;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Game;

// Function to initialize the game board
void initializeBoard(Game* game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0) {
                if (i < 3) {
                    game->board[i][j] = PLAYER1;
                } else if (i > 4) {
                    game->board[i][j] = PLAYER2;
                } else {
                    game->board[i][j] = EMPTY;
                }
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
}

// Function to display the board
void displayBoard(Game* game) {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == EMPTY)
                printf(". ");
            else if (game->board[i][j] == PLAYER1)
                printf("1 ");
            else
                printf("2 ");
        }
        printf("\n");
    }
}

// Recursive function to check for valid moves
bool isValidMove(Game* game, int fromX, int fromY, int toX, int toY) {
    // Check move bounds and whether the destination is empty
    if (toX < 0 || toY < 0 || toX >= BOARD_SIZE || toY >= BOARD_SIZE) {
        return FALSE;
    }
    if (game->board[toX][toY] != EMPTY) {
        return FALSE;
    }
    if (abs(fromX - toX) == 1 && abs(fromY - toY) == 1) {
        return TRUE; // Simple move
    }
    if (abs(fromX - toX) == 2 && abs(fromY - toY) == 2) {
        int midX = (fromX + toX) / 2;
        int midY = (fromY + toY) / 2;
        if ((game->board[midX][midY] == PLAYER1 && game->board[fromX][fromY] == PLAYER2) || 
            (game->board[midX][midY] == PLAYER2 && game->board[fromX][fromY] == PLAYER1)) {
            return TRUE; // Jump move
        }
    }
    return FALSE;
}

// Move function that processes player turns
bool movePiece(Game* game, char fromCol, int fromRow, char toCol, int toRow) {
    int fromX = fromRow - 1;
    int fromY = fromCol - 'A';
    int toX = toRow - 1;
    int toY = toCol - 'A';

    if(isValidMove(game, fromX, fromY, toX, toY)) {
        game->board[toX][toY] = game->board[fromX][fromY];
        game->board[fromX][fromY] = EMPTY;

        // Handle jumping over pieces
        if (abs(fromX - toX) == 2) {
            int midX = (fromX + toX) / 2;
            int midY = (fromY + toY) / 2;
            game->board[midX][midY] = EMPTY;
        }
        return TRUE;
    }
    return FALSE;
}

// Function for player input and processing their move
void playerTurn(Game* game, int player) {
    char fromCol, toCol;
    int fromRow, toRow;
    printf("Player %d's turn (Format: A1 B2): ", player);
    scanf(" %c%d %c%d", &fromCol, &fromRow, &toCol, &toRow);
    
    if (movePiece(game, fromCol, fromRow, toCol, toRow)) {
        displayBoard(game);
        // Check for winners or further logic after a successful move
    } else {
        printf("Invalid move, try again.\n");
        playerTurn(game, player); // Recursive call for invalid moves
    }
}

int main() {
    Game game;
    initializeBoard(&game);
    displayBoard(&game);
    
    int turn = 1; // Start with player 1
    while (1) {
        playerTurn(&game, turn);
        turn = (turn == 1) ? 2 : 1; // Switch turns
    }
    
    return 0;
}