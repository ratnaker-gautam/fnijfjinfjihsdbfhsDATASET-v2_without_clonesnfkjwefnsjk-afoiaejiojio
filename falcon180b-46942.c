//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to roll a dice
int rollDice() {
    return rand() % 6 + 1;
}

// Function to play a game
void playGame() {
    int playerScore = 0;
    int computerScore = 0;
    int round = 0;
    int playerRoll, computerRoll;

    // Play until one player reaches 10 points
    while (playerScore < 10 && computerScore < 10) {
        // Roll dice for both players
        playerRoll = rollDice();
        computerRoll = rollDice();

        printf("Round %d:\n", round + 1);
        printf("You rolled a %d\n", playerRoll);
        printf("Computer rolled a %d\n", computerRoll);

        // Determine winner of round
        if (playerRoll > computerRoll) {
            playerScore++;
            printf("You win the round!\n");
        } else if (computerRoll > playerRoll) {
            computerScore++;
            printf("Computer wins the round!\n");
        } else {
            printf("It's a tie!\n");
        }

        // Increment round number
        round++;
    }

    // Print final scores
    printf("\nFinal scores:\n");
    printf("You: %d\n", playerScore);
    printf("Computer: %d\n", computerScore);

    // Determine overall winner
    if (playerScore > computerScore) {
        printf("You win the game!\n");
    } else if (computerScore > playerScore) {
        printf("Computer wins the game!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator with current time
    playGame();
    return 0;
}