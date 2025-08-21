//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 40
#define MAX_HEIGHT 20

int main()
{
    system("clear");
    printf("***************************************\n");
    printf("Welcome to the Cave of Wonders!\n");
    printf("***************************************\n");

    // Create a 2D array to store the cave map
    int caveMap[MAX_HEIGHT][MAX_WIDTH] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Randomly generate the cave map
    for (int i = 0; i < MAX_HEIGHT; i++)
    {
        for (int j = 0; j < MAX_WIDTH; j++)
        {
            caveMap[i][j] = rand() % 3;
        }
    }

    // Display the cave map
    for (int i = 0; i < MAX_HEIGHT; i++)
    {
        for (int j = 0; j < MAX_WIDTH; j++)
        {
            printf("%c ", caveMap[i][j] + 32);
        }
        printf("\n");
    }

    // The player's turn
    printf("Enter your move (e.g. N, S, E, W): ");
    char move = getchar();

    // Check if the player's move is valid
    if (move == 'N' || move == 'S' || move == 'E' || move == 'W')
    {
        // Move the player
        switch (move)
        {
            case 'N':
                caveMap[0][0] = 2;
                break;
            case 'S':
                caveMap[MAX_HEIGHT - 1][0] = 2;
                break;
            case 'E':
                caveMap[0][MAX_WIDTH - 1] = 2;
                break;
            case 'W':
                caveMap[0][0] = 2;
                break;
        }

        // Display the updated cave map
        for (int i = 0; i < MAX_HEIGHT; i++)
        {
            for (int j = 0; j < MAX_WIDTH; j++)
            {
                printf("%c ", caveMap[i][j] + 32);
            }
            printf("\n");
        }

        // Check if the player has won
        if (caveMap[0][0] == 2)
        {
            printf("Congratulations! You have won!");
        }
        else
        {
            printf("Try again!");
        }
    }
    else
    {
        printf("Invalid move. Please try again.");
    }

    return 0;
}