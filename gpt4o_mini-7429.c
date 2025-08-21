//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SCORE 20

// Function to roll the dice
int rollDice() {
    return (rand() % 6) + 1; // Returns a number between 1 and 6
}

// Function to print the current scores
void printScores(int score1, int score2) {
    printf("Player 1 Score: %d\n", score1);
    printf("Player 2 Score: %d\n", score2);
    printf("--------------------------\n");
}

int main() {
    int player1Score = 0;
    int player2Score = 0;
    int currentPlayer = 1; // Start with Player 1
    int diceRoll;
    char choice;

    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Dice Rolling Game!\n");
    printf("First player to reach a score of %d wins!\n\n", MAX_SCORE);

    // Game loop
    while (player1Score < MAX_SCORE && player2Score < MAX_SCORE) {
        // Print current scores
        printScores(player1Score, player2Score);

        // Current player's turn
        printf("Player %d's turn. Press any key to roll the dice...\n", currentPlayer);
        getchar(); // Wait for user input
        diceRoll = rollDice(); // Roll the dice
        
        printf("Player %d rolled a %d!\n", currentPlayer, diceRoll);
        
        // Add the rolled value to the current player's score
        if (currentPlayer == 1) {
            player1Score += diceRoll;
        } else {
            player2Score += diceRoll;
        }

        // Check if the current player has won
        if (currentPlayer == 1 && player1Score >= MAX_SCORE) {
            printf("Player 1 wins with a score of %d!\n", player1Score);
            break;
        } else if (currentPlayer == 2 && player2Score >= MAX_SCORE) {
            printf("Player 2 wins with a score of %d!\n", player2Score);
            break;
        }

        // Switch players
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
        printf("\n");
    }

    // Final scores display
    printScores(player1Score, player2Score);
    printf("Game Over! Thank you for playing.\n");

    return 0;
}