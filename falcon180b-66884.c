//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Function to generate a random number between 1 and 6
int rollDice() {
    return rand() % 6 + 1;
}

// Function to print the result of the dice roll
void printResult(int result) {
    printf("You rolled a %d!\n", result);
}

// Function to play the game
void playGame() {
    int playerScore = 0;
    int computerScore = 0;
    bool playerTurn = true;

    while (playerScore < 10 && computerScore < 10) {
        if (playerTurn) {
            printf("Your turn! Roll the dice: ");
            int playerResult = rollDice();
            printf("You rolled a %d.\n", playerResult);
            playerScore += playerResult;
        } else {
            printf("Computer's turn! Rolling dice...\n");
            int computerResult = rollDice();
            printf("Computer rolled a %d.\n", computerResult);
            computerScore += computerResult;
        }

        if (playerScore >= 10) {
            printf("Congratulations! You win!\n");
            break;
        } else if (computerScore >= 10) {
            printf("Sorry, you lose.\n");
            break;
        }

        playerTurn =!playerTurn;
    }
}

int main() {
    srand(time(NULL));
    playGame();
    return 0;
}