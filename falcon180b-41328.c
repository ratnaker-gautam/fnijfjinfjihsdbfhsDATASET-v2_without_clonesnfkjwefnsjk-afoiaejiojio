//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 6
int rollDice() {
    return rand() % 6 + 1;
}

// Function to print the result of a dice roll
void printResult(int result) {
    printf("You rolled a %d!\n", result);
}

// Function to play a game of dice
void playGame() {
    int playerScore = 0;
    int computerScore = 0;
    int rounds = 0;

    srand(time(NULL)); // Seed the random number generator with the current time

    while (rounds < 5) { // Play 5 rounds
        printf("Round %d:\n", ++rounds);
        playerScore += rollDice(); // Player rolls the dice
        computerScore += rollDice(); // Computer rolls the dice
        printf("Player score: %d\n", playerScore);
        printf("Computer score: %d\n", computerScore);

        if (playerScore > computerScore) {
            printf("You win this round!\n");
            playerScore += 10;
        } else if (computerScore > playerScore) {
            printf("Computer wins this round!\n");
            computerScore += 10;
        } else {
            printf("It's a tie!\n");
        }
    }

    if (playerScore > computerScore) {
        printf("You win the game!\n");
    } else if (computerScore > playerScore) {
        printf("Computer wins the game!\n");
    } else {
        printf("It's a tie game!\n");
    }
}

int main() {
    playGame();
    return 0;
}