//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Checkers game logic
bool isValidMove(int board[8][8], int row, int col, int player);
bool isGameOver(int board[8][8], int player);
void printBoard(int board[8][8]);
int main() {
    // Create the initial board
    int board[8][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };

    // Set the starting player
    int startingPlayer = 1;
    int player = startingPlayer;

    while (!isGameOver(board, player)) {
        // Print the current board
        printBoard(board);

        // Get user input for row and column
        int row, col;
        printf("Enter row: ");
        scanf("%d", &row);
        printf("Enter column: ");
        scanf("%d", &col);

        // Check if the move is valid
        if (isValidMove(board, row, col, player)) {
            // Make the move
            board[row][col] = player;

            // Switch to the other player
            player = 1 - player;

            // Check if the game is over
            if (isGameOver(board, player)) {
                break;
            }
        } else {
            printf("Invalid move!\n");
        }
    }

    printf("Game over!\n");
    return 0;
}

// Check if a move is valid
bool isValidMove(int board[8][8], int row, int col, int player) {
    // Check if the row and column are within bounds
    if (row < 0 || row >= 8 || col < 0 || col >= 8) {
        return false;
    }

    // Check if the cell is empty or belongs to the opponent
    if (board[row][col]!= 0 && board[row][col]!= player) {
        return false;
    }

    // Check if the move results in a capture
    if (board[row][col] == 0) {
        int oppositePlayer = 1 - player;

        // Check diagonally up-left
        if (row > 0 && col > 0 && board[row-1][col-1] == oppositePlayer) {
            return true;
        }

        // Check diagonally up-right
        if (row > 0 && col < 7 && board[row-1][col+1] == oppositePlayer) {
            return true;
        }

        // Check diagonally down-left
        if (row < 7 && col > 0 && board[row+1][col-1] == oppositePlayer) {
            return true;
        }

        // Check diagonally down-right
        if (row < 7 && col < 7 && board[row+1][col+1] == oppositePlayer) {
            return true;
        }
    }

    return false;
}

// Check if the game is over
bool isGameOver(int board[8][8], int player) {
    int redCount = 0;
    int blackCount = 0;

    // Count the number of red and black pieces on the board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == player) {
                redCount++;
            } else {
                blackCount++;
            }
        }
    }

    // Check if one player has won
    if (redCount == 8) {
        return true;
    } else if (blackCount == 8) {
        return true;
    }

    // Check if the board is full
    if (redCount == 0 && blackCount == 0) {
        return true;
    }

    return false;
}

// Print the current board
void printBoard(int board[8][8]) {
    printf("      0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < 8; i++) {
        printf("  %02d ", i);
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == 0) {
                printf("   ");
            } else if (board[i][j] == 1) {
                printf(" R ");
            } else if (board[i][j] == 2) {
                printf(" B ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}