//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables
int boardSize = 8;
char board[8][8];
int player1Score = 0;
int player2Score = 0;
int currentPlayer = 1;

// Function Declarations
void printBoard();
void movePiece();
void capturePiece();
void changeTurns();
void checkWin();

// Main Function
int main() {
    // Initialize the board
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            if ((i + j) % 2 == 0) {
                board[i][j] = ' ';
            } else if (i < 3) {
                board[i][j] = 'p';
            } else if (i > 4) {
                board[i][j] = 'c';
            } else {
                board[i][j] = ' ';
            }
        }
    }

    // Print the initial board
    printBoard();

    // Game Loop
    while (1) {
        // Get the player's move
        movePiece();

        // Check if a piece was captured
        capturePiece();

        // Change turns
        changeTurns();

        // Check if the game is over
        checkWin();

        // Print the updated board
        printBoard();
    }

    return 0;
}

// Function Definitions

// Prints the board to the console
void printBoard() {
    printf("  ");
    for (int i = 0; i < boardSize; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < boardSize; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < boardSize; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Gets the player's move and moves the piece
void movePiece() {
    int startX, startY, endX, endY;

    printf("Player %d's turn:\n", currentPlayer);

    // Get the starting coordinates
    printf("Enter the starting coordinates (row, column): ");
    scanf("%d %d", &startX, &startY);

    // Get the ending coordinates
    printf("Enter the ending coordinates (row, column): ");
    scanf("%d %d", &endX, &endY);

    // Check if the move is valid
    if (board[startX - 1][startY - 1] != ('p' + currentPlayer - 1) && board[startX - 1][startY - 1] != ('c' + currentPlayer - 1)) {
        printf("Invalid move! Please try again.\n");
        return;
    }

    // Move the piece
    board[endX - 1][endY - 1] = board[startX - 1][startY - 1];
    board[startX - 1][startY - 1] = ' ';
}

// Checks if a piece was captured
void capturePiece() {
    // Check if a black piece was captured
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            if (board[i][j] == 'p' && i == 7) {
                board[i][j] = 'c';
                player1Score++;
            }
        }
    }

    // Check if a red piece was captured
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            if (board[i][j] == 'c' && i == 0) {
                board[i][j] = 'p';
                player2Score++;
            }
        }
    }
}

// Changes turns
void changeTurns() {
    currentPlayer = 3 - currentPlayer;
}

// Checks if the game is over
void checkWin() {
    int blackCount = 0;
    int redCount = 0;

    // Count the number of black and red pieces
    for (int i = 0; i < boardSize; i++) {
        for (int j = 0; j < boardSize; j++) {
            if (board[i][j] == 'p') {
                blackCount++;
            } else if (board[i][j] == 'c') {
                redCount++;
            }
        }
    }

    // Check if one of the players has won
    if (blackCount == 0) {
        printf("Red wins!\n");
        exit(0);
    } else if (redCount == 0) {
        printf("Black wins!\n");
        exit(0);
    }
}