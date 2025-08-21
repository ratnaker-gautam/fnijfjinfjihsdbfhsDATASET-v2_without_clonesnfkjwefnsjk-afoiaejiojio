//Falcon-180B DATASET v1.0 Category: Table Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define global variables
int playerScore = 0;
int computerScore = 0;
int choice;
int computerChoice;
int round = 1;

// Function to generate a random choice for the computer
void computerPlay() {
    srand(time(0));
    computerChoice = rand() % 3;
}

// Function to determine the winner
void determineWinner() {
    if (playerScore > computerScore) {
        printf("You win!");
    } else if (computerScore > playerScore) {
        printf("Computer wins!");
    } else {
        printf("It's a tie!");
    }
}

// Function to play the game
void playGame() {
    int playAgain = 1;

    while (playAgain) {
        // Player's turn
        printf("Round %d\n", round);
        printf("Choose rock, paper, or scissors: ");
        scanf("%d", &choice);

        computerPlay();

        if (choice == computerChoice) {
            printf("It's a tie!");
        } else if ((choice == 1 && computerChoice == 2) ||
                   (choice == 2 && computerChoice == 1) ||
                   (choice == 3 && computerChoice == 2) ||
                   (choice == 2 && computerChoice == 3)) {
            printf("You win!");
            playerScore++;
        } else {
            printf("Computer wins!");
            computerScore++;
        }

        printf("\nPlayer score: %d\n", playerScore);
        printf("Computer score: %d\n", computerScore);

        printf("Do you want to play again? (y/n): ");
        char playAgainChar;
        scanf(" %c", &playAgainChar);

        if (playAgainChar == 'n') {
            playAgain = 0;
        }
    }
}

int main() {
    printf("Welcome to Rock Paper Scissors!\n");
    playGame();

    return 0;
}