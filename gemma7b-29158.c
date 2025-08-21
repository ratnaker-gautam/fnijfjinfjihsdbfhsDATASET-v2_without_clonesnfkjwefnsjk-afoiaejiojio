//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Welcome to the Temple of Terror!\n");

    // Create a 5x5 grid of squares
    int grid[25] = {0};
    for(int i = 0; i < 25; i++)
    {
        grid[i] = 0;
    }

    // Place the treasure in a random square
    int treasure_loc = rand() % 25;
    grid[treasure_loc] = 1;

    // Initialize the player's position
    int x = 0, y = 0;

    // Game loop
    while(!grid[x + y * 5])
    {
        // Display the grid
        for(int i = 0; i < 5; i++)
        {
            for(int j = 0; j < 5; j++)
            {
                printf("%c ", grid[i + j * 5] ? '#' : '.');
            }
            printf("\n");
        }

        // Get the player's move
        char move = getchar();

        // Move the player
        switch(move)
        {
            case 'w':
                y--;
                break;
            case 'a':
                x--;
                break;
            case 's':
                y++;
                break;
            case 'd':
                x++;
                break;
        }

        // Check if the player has found the treasure
        if(x == treasure_loc && y == treasure_loc)
        {
            printf("You have found the treasure!\n");
            break;
        }
    }

    // Game over
    printf("Game over!\n");

    return 0;
}