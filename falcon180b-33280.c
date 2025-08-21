//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 6 (inclusive)
int rollDice() {
    return rand() % 6 + 1;
}

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Declare variables
    int player1Score = 0;
    int player2Score = 0;
    int roundsToPlay = 5;

    // Print a welcome message
    printf("Welcome to the game of chance, dear Romeo and Juliet!\n");
    printf("In this game, you will each take turns rolling a six-sided die.\n");
    printf("The player with the highest score after %d rounds will be declared the winner!\n\n", roundsToPlay);

    // Play each round
    for (int i = 1; i <= roundsToPlay; i++) {
        // Print the current round number
        printf("Round %d:\n", i);

        // Player 1's turn
        printf("Juliet, it's your turn to roll the die.\n");
        int roll1 = rollDice();
        player1Score += roll1;
        printf("You rolled a %d!\n", roll1);

        // Player 2's turn
        printf("Now it's Romeo's turn.\n");
        int roll2 = rollDice();
        player2Score += roll2;
        printf("You rolled a %d!\n", roll2);

        // Determine the winner of the round
        if (roll1 > roll2) {
            printf("Juliet wins this round with a score of %d!\n", roll1);
        } else if (roll2 > roll1) {
            printf("Romeo wins this round with a score of %d!\n", roll2);
        } else {
            printf("It's a tie! Both players scored %d.\n", roll1);
        }

        // Print the current scores
        printf("\nCurrent scores:\n");
        printf("Juliet: %d\n", player1Score);
        printf("Romeo: %d\n\n", player2Score);
    }

    // Determine the overall winner
    if (player1Score > player2Score) {
        printf("Congratulations, Juliet! You are the winner of the game with a total score of %d.\n", player1Score);
    } else if (player2Score > player1Score) {
        printf("Well done, Romeo! You are the winner of the game with a total score of %d.\n", player2Score);
    } else {
        printf("It's a tie! Both players ended the game with a total score of %d.\n", player1Score);
    }

    return 0;
}