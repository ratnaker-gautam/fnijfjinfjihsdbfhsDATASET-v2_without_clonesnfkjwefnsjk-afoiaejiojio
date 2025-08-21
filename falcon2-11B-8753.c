//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // Initialize random number generator

    int player1Score = 0;
    int player2Score = 0;

    printf("Welcome to the Table Game!\n");
    printf("Player 1: %d\n", player1Score);
    printf("Player 2: %d\n", player2Score);

    // Function to roll dice
    int rollDice() {
        return (rand() % 6) + 1; // Return random number between 1 and 6
    }

    // Function to play game
    void playGame() {
        int player1Score = 0;
        int player2Score = 0;

        // Roll dice for player 1
        int dice1 = rollDice();
        printf("Player 1 rolls %d.\n", dice1);

        // Roll dice for player 2
        int dice2 = rollDice();
        printf("Player 2 rolls %d.\n", dice2);

        // Add up dice values
        int totalScore = dice1 + dice2;
        printf("Total score: %d\n", totalScore);

        // Update scores
        if (totalScore > 7) {
            player1Score += totalScore - 7;
            player2Score += 0; // Player 2 gets 0 points
        } else {
            player1Score += 0;
            player2Score += totalScore - 1; // Player 2 gets 1 point
        }

        // Print scores
        printf("Player 1: %d\n", player1Score);
        printf("Player 2: %d\n", player2Score);
    }

    // Play game
    playGame();

    return 0;
}