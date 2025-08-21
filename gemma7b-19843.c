//Gemma-7B DATASET v1.0 Category: Dice Roller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int nPlayers = 2;
    int playerTurn = 0;
    int rollResult = 0;
    int totalScore = 0;
    char **playerNames = NULL;

    // Allocate memory for player names
    playerNames = (char**)malloc(nPlayers * sizeof(char*));

    // Get player names
    for(int i = 0; i < nPlayers; i++)
    {
        playerNames[i] = (char*)malloc(20 * sizeof(char));
        printf("Enter player name: ");
        scanf("%s", playerNames[i]);
    }

    // Initialize game loop
    while(totalScore < 100)
    {
        // Display current player's turn
        printf("%s's turn:\n", playerNames[playerTurn]);

        // Roll the dice
        rollResult = rand() % 6 + 1;

        // Display roll result
        printf("You rolled a %d.\n", rollResult);

        // Add roll result to total score
        totalScore += rollResult;

        // Increment player turn
        playerTurn = (playerTurn + 1) % nPlayers;
    }

    // Display final scores
    for(int i = 0; i < nPlayers; i++)
    {
        printf("%s's final score: %d\n", playerNames[i], totalScore);
    }

    // Free allocated memory
    for(int i = 0; i < nPlayers; i++)
    {
        free(playerNames[i]);
    }
    free(playerNames);

    return 0;
}