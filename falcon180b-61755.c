//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 6
#define SIDES 6

// Function to roll a single die
int rollDie() {
    return rand() % SIDES + 1;
}

// Function to roll multiple dice and return the total
int rollDice(int numDice) {
    int total = 0;
    for (int i = 0; i < numDice; i++) {
        total += rollDie();
    }
    return total;
}

// Function to display the result of a roll
void displayRoll(int roll) {
    printf("You rolled a %d on %d dice.\n", roll, NUM_DICE);
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    int playerScore = 0;
    int computerScore = 0;

    // Play until someone reaches 100 points
    while (playerScore < 100 && computerScore < 100) {
        printf("Your score: %d\nComputer score: %d\n", playerScore, computerScore);

        // Player's turn
        int playerRoll = rollDice(NUM_DICE);
        displayRoll(playerRoll);
        playerScore += playerRoll;

        // Computer's turn
        int computerRoll = rollDice(NUM_DICE);
        displayRoll(computerRoll);
        computerScore += computerRoll;

        printf("\n");
    }

    // Determine the winner
    if (playerScore >= 100) {
        printf("Congratulations, you win!\n");
    } else {
        printf("Sorry, you lose.\n");
    }

    return 0;
}