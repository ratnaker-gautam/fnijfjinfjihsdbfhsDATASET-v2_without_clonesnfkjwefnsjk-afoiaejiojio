//Gemma-7B DATASET v1.0 Category: Table Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n;
    printf("Enter the number of players: ");
    scanf("%d", &n);

    if (n == 1)
    {
        printf("You are playing alone.\n");
    }
    else
    {
        printf("Starting the game...\n");

        // Create an array of players' names
        char **players = (char **)malloc(n * sizeof(char *));
        for (int i = 0; i < n; i++)
        {
            players[i] = (char *)malloc(20 * sizeof(char));
            printf("Enter the name of player %d: ", i + 1);
            scanf("%s", players[i]);
        }

        // Play the game
        playGame(n, players);
    }

    return 0;
}

void playGame(int n, char **players)
{
    // Determine the winner
    int winner = determineWinner(n, players);

    // If there is a winner, announce it
    if (winner != -1)
    {
        printf("The winner is: %s.\n", players[winner]);
    }
    // Otherwise, continue the game
    else
    {
        playGame(n, players);
    }
}

int determineWinner(int n, char **players)
{
    // Check if the player has won
    for (int i = 0; i < n; i++)
    {
        if (players[i][0] == 'Y')
        {
            return i;
        }
    }

    // If no one has won, return -1
    return -1;
}