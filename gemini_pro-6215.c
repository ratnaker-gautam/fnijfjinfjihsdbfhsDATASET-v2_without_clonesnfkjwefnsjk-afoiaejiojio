//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Express our gratitude for the blessings of programming
char *blessings[] = {
    "May the code compile without errors",
    "May the variables be well-defined",
    "May the logic flow smoothly",
    "May the output be enlightening",
    "May the user be delighted"
};

// Roll a virtual die and return a random number between 1 and 6
int roll_die() {
    srand(time(NULL)); // Seed the random number generator with the current time
    return (rand() % 6) + 1; // Generate a random number between 0 and 5, then add 1 to get a number between 1 and 6
}

// Play a simple dice rolling game
int main() {
    int player1_score = 0, player2_score = 0; // Initialize the player scores

    // Roll the dice for each player until one of them reaches a score of 100 or more
    while (player1_score < 100 && player2_score < 100) {
        // Roll the dice for player 1
        printf("Player 1 rolls the die...\n");
        int player1_roll = roll_die();
        printf("Player 1 rolled %d\n", player1_roll);
        player1_score += player1_roll; // Add the roll to the player's score

        // Check if player 1 has won
        if (player1_score >= 100) {
            printf("Player 1 wins!\n");
            break;
        }

        // Roll the dice for player 2
        printf("Player 2 rolls the die...\n");
        int player2_roll = roll_die();
        printf("Player 2 rolled %d\n", player2_roll);
        player2_score += player2_roll; // Add the roll to the player's score

        // Check if player 2 has won
        if (player2_score >= 100) {
            printf("Player 2 wins!\n");
            break;
        }
    }

    // Express our gratitude for the opportunity to play the game
    printf("\nMay the blessings of the coding gods be upon you!\n");
    for (int i = 0; i < 5; i++) {
        printf("%s\n", blessings[i]);
    }

    return 0;
}