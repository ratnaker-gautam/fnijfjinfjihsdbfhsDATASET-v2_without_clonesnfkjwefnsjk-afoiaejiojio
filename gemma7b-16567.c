//Gemma-7B DATASET v1.0 Category: Dice Roller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROLLS 3

int main()
{
    int numPlayers = 2;
    int rollsPerPlayer = 0;
    int currentRoll = 0;
    int playerScores[numPlayers];

    // Initialize player scores
    for (int i = 0; i < numPlayers; i++)
    {
        playerScores[i] = 0;
    }

    // Start the game loop
    while (rollsPerPlayer < MAX_ROLLS)
    {
        // Roll the dice
        int rollResult = rand() % 6 + 1;

        // Add the roll result to the current roll
        currentRoll += rollResult;

        // Check if the current roll is the highest roll for the player
        if (currentRoll > playerScores[0])
        {
            playerScores[0] = currentRoll;
        }

        // Increment the number of rolls for the player
        rollsPerPlayer++;

        // Print the results of the roll
        printf("Player 1 rolled a %d.\n", rollResult);
        printf("Current roll: %d.\n", currentRoll);
        printf("High roll: %d.\n", playerScores[0]);
    }

    // Print the final scores
    for (int i = 0; i < numPlayers; i++)
    {
        printf("Player %d's final score: %d.\n", i + 1, playerScores[i]);
    }

    return 0;
}