//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// Define the game board
int board[8][8] = {
    {1, 2, 3, 4, 5, 6, 7, 8},
    {9, 10, 11, 12, 13, 14, 15, 16},
    {17, 18, 19, 20, 21, 22, 23, 24},
    {25, 26, 27, 28, 29, 30, 31, 32},
    {33, 34, 35, 36, 37, 38, 39, 40},
    {41, 42, 43, 44, 45, 46, 47, 48},
    {49, 50, 51, 52, 53, 54, 55, 56},
    {57, 58, 59, 60, 61, 62, 63, 64}
};

// Function to print the game board
void printBoard() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a move is valid
int isValidMove(int row, int col) {
    return row >= 0 && row < 8 && col >= 0 && col < 8 && board[row][col] == 0;
}

// Function to play the game
int playGame() {
    int playerTurn = 1;
    int winner = 0;
    int moves = 0;

    // Loop until the game ends
    while (winner == 0) {
        // Print the current state of the game board
        printf("Turn %d:\n", playerTurn);
        printBoard();

        // Get the player's move
        printf("Player %d, enter your move (row, column): ", playerTurn);
        int row, col;
        if (scanf("%d %d", &row, &col)!= 2) {
            fprintf(stderr, "Invalid input.\n");
            return 1;
        }
        while (!isValidMove(row, col)) {
            printf("Invalid move. Try again.\n");
            printf("Player %d, enter your move (row, column): ", playerTurn);
            if (scanf("%d %d", &row, &col)!= 2) {
                fprintf(stderr, "Invalid input.\n");
                return 1;
            }
        }

        // Update the game board
        board[row][col] = playerTurn;
        moves++;

        // Check for a winner
        int numWinner = 0;
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (board[i][j] == 0) continue;
                int diag1 = i - j;
                int diag2 = i + j;
                if (diag1 == diag2 && board[diag1][diag1] == board[i][j]) {
                    numWinner = board[i][j];
                    break;
                }
            }
        }
        if (numWinner!= 0) {
            winner = numWinner;
        }

        // Switch to the other player's turn
        playerTurn = (playerTurn == 1)? 2 : 1;
    }

    // Print the final state of the game board
    printf("Game over!\n");
    printBoard();
    printf("Player %d wins!\n", winner);

    // Return the number of moves made
    return moves;
}

// Main function
int main() {
    srand(time(NULL));
    int moves = playGame();
    printf("Total moves made: %d\n", moves);
    return 0;
}