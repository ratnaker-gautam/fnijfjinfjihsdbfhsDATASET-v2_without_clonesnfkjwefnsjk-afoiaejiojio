//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to roll a dice
int rollDice() {
    int randomNumber;
    srand(time(NULL));
    randomNumber = rand() % 6 + 1;
    return randomNumber;
}

// Function to play the game
void playGame() {
    int playerScore = 0, computerScore = 0;
    int playerTurn = 1, gameFinished = 0;

    // Loop until game is finished
    while (!gameFinished) {
        // Roll dice for player
        int playerDice = rollDice();

        // Roll dice for computer
        int computerDice = rollDice();

        // Determine winner of round
        if (playerDice > computerDice) {
            printf("You win this round!\n");
            playerScore++;
        } else if (computerDice > playerDice) {
            printf("Computer wins this round.\n");
            computerScore++;
        } else {
            printf("It's a tie!\n");
        }

        // Check if game is finished
        if (playerScore == 5 || computerScore == 5) {
            gameFinished = 1;
        }

        // Switch turns
        playerTurn =!playerTurn;
    }

    // Print final scores
    printf("Final scores:\n");
    printf("You: %d\n", playerScore);
    printf("Computer: %d\n", computerScore);

    if (playerScore > computerScore) {
        printf("You win the game!\n");
    } else if (computerScore > playerScore) {
        printf("Computer wins the game.\n");
    } else {
        printf("It's a tie game.\n");
    }
}

int main() {
    playGame();
    return 0;
}