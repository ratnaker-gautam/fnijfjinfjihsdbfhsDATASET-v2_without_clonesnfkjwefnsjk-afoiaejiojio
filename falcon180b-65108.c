//Falcon-180B DATASET v1.0 Category: Educational ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 6 (inclusive)
int rollDice() {
    return rand() % 6 + 1;
}

// Function to print the current state of the game
void printBoard(int player1Score, int player2Score) {
    printf("\n");
    printf("      Player 1 Score: %d\n", player1Score);
    printf("      Player 2 Score: %d\n", player2Score);
}

// Main function
int main() {
    srand(time(0)); // Seed the random number generator with the current time

    int player1Score = 0;
    int player2Score = 0;

    while (player1Score < 5 && player2Score < 5) {
        // Roll the dice for each player
        int player1Roll = rollDice();
        int player2Roll = rollDice();

        // Print the result of each roll
        printf("Player 1 rolled: %d\n", player1Roll);
        printf("Player 2 rolled: %d\n", player2Roll);

        // Update the scores based on the rolls
        if (player1Roll > player2Roll) {
            player1Score++;
        } else if (player2Roll > player1Roll) {
            player2Score++;
        } else {
            // If the rolls are equal, roll again
            printf("Tie! Rolling again...\n");
        }

        // Print the current state of the game
        printBoard(player1Score, player2Score);
    }

    // Declare the winner
    if (player1Score == 5) {
        printf("\nPlayer 1 wins!\n");
    } else {
        printf("\nPlayer 2 wins!\n");
    }

    return 0;
}