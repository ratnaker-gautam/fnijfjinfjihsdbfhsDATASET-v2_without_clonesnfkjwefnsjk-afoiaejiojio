//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game board dimensions
#define ROWS 6
#define COLUMNS 7

// Player types
#define PLAYER1 'X'
#define PLAYER2 'O'

// Game state
#define RUNNING 0
#define PLAYER1_WIN 1
#define PLAYER2_WIN 2
#define TIE 3

// Function to initialize the game board
void initializeBoard(char board[][COLUMNS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            board[i][j] = ' ';
        }
    }
}

// Function to print the game board
void printBoard(char board[][COLUMNS]) {
    printf("  1   2   3   4   5   6   7\n");
    for (int i = 0; i < ROWS; i++) {
        printf("|");
        for (int j = 0; j < COLUMNS; j++) {
            printf(" %c |", board[i][j]);
        }
        printf("\n");
    }
}

// Function to get the player's move
int getPlayerMove(char player) {
    int move;
    printf("Player %c, enter your move (1-7): ", player);
    scanf("%d", &move);
    return move - 1; // Adjust for 0-based indexing
}

// Function to drop a piece into the board
void dropPiece(char board[][COLUMNS], char player, int column) {
    int row = ROWS - 1;
    while (board[row][column] != ' ') {
        row--;
    }
    board[row][column] = player;
}

// Function to check for a win
int checkForWin(char board[][COLUMNS]) {
    // Check for horizontal wins
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS - 3; j++) {
            if (board[i][j] != ' ' && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i][j + 3]) {
                return board[i][j] == PLAYER1 ? PLAYER1_WIN : PLAYER2_WIN;
            }
        }
    }

    // Check for vertical wins
    for (int j = 0; j < COLUMNS; j++) {
        for (int i = 0; i < ROWS - 3; i++) {
            if (board[i][j] != ' ' && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i][j] == board[i + 3][j]) {
                return board[i][j] == PLAYER1 ? PLAYER1_WIN : PLAYER2_WIN;
            }
        }
    }

    // Check for diagonal wins (top-left to bottom-right)
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 0; j < COLUMNS - 3; j++) {
            if (board[i][j] != ' ' && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2] && board[i][j] == board[i + 3][j + 3]) {
                return board[i][j] == PLAYER1 ? PLAYER1_WIN : PLAYER2_WIN;
            }
        }
    }

    // Check for diagonal wins (top-right to bottom-left)
    for (int i = 0; i < ROWS - 3; i++) {
        for (int j = 3; j < COLUMNS; j++) {
            if (board[i][j] != ' ' && board[i][j] == board[i + 1][j - 1] && board[i][j] == board[i + 2][j - 2] && board[i][j] == board[i + 3][j - 3]) {
                return board[i][j] == PLAYER1 ? PLAYER1_WIN : PLAYER2_WIN;
            }
        }
    }

    // Check for tie
    int numEmptyCells = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (board[i][j] == ' ') {
                numEmptyCells++;
            }
        }
    }
    if (numEmptyCells == 0) {
        return TIE;
    }

    // No win or tie yet
    return RUNNING;
}

// Main game loop
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create the game board
    char board[ROWS][COLUMNS];
    initializeBoard(board);

    // Game state
    int gameState = RUNNING;

    // Player turns
    char currentPlayer = PLAYER1;

    // Main game loop
    while (gameState == RUNNING) {
        // Print the game board
        printBoard(board);

        // Get the player's move
        int move = getPlayerMove(currentPlayer);

        // Drop the piece into the board
        dropPiece(board, currentPlayer, move);

        // Check for a win
        gameState = checkForWin(board);

        // Switch to the other player
        currentPlayer = currentPlayer == PLAYER1 ? PLAYER2 : PLAYER1;
    }

    // Print the game result
    switch (gameState) {
        case PLAYER1_WIN:
            printf("Player 1 wins!\n");
            break;
        case PLAYER2_WIN:
            printf("Player 2 wins!\n");
            break;
        case TIE:
            printf("Tie game!\n");
            break;
    }

    return 0;
}