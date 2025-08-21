//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
/*
 * Bingo Simulator
 *
 * Written by: Your Name
 * Date: Today's Date
 *
 * This program simulates a game of bingo.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 75
int generateRandomNumber() {
    return rand() % 75 + 1;
}

// Function to display the bingo board
void displayBingoBoard(int board[75]) {
    for (int i = 0; i < 75; i++) {
        if (i % 5 == 0) {
            printf("\n");
        }
        printf("%d ", board[i]);
    }
    printf("\n");
}

// Function to check if the game is over
int isGameOver(int board[75], int calledNumbers[25]) {
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 75; j++) {
            if (board[j] == calledNumbers[i]) {
                return 0;
            }
        }
    }
    return 1;
}

// Main function
int main() {
    // Initialize the bingo board
    int board[75];
    for (int i = 0; i < 75; i++) {
        board[i] = i + 1;
    }

    // Shuffle the board
    srand(time(NULL));
    for (int i = 0; i < 75; i++) {
        int randomIndex = rand() % 75;
        int temp = board[i];
        board[i] = board[randomIndex];
        board[randomIndex] = temp;
    }

    // Display the bingo board
    displayBingoBoard(board);

    // Initialize the called numbers
    int calledNumbers[25];
    for (int i = 0; i < 25; i++) {
        calledNumbers[i] = generateRandomNumber();
    }

    // Check if the game is over
    while (!isGameOver(board, calledNumbers)) {
        // Display the called numbers
        printf("Called numbers: ");
        for (int i = 0; i < 25; i++) {
            printf("%d ", calledNumbers[i]);
        }
        printf("\n");

        // Check if the player has won
        int playerHasWon = 0;
        for (int i = 0; i < 25; i++) {
            for (int j = 0; j < 75; j++) {
                if (board[j] == calledNumbers[i]) {
                    playerHasWon = 1;
                    break;
                }
            }
            if (playerHasWon) {
                break;
            }
        }

        // If the player has won, display a message
        if (playerHasWon) {
            printf("You have won the game!\n");
            return 0;
        }

        // If the game is not over, display a message
        printf("The game is not over yet.\n");
    }

    // If the game is over, display a message
    printf("The game is over.\n");
    return 0;
}