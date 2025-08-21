//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

int main()
{
    // Game variables
    int x = 0, y = 0, direction = 1, score = 0, map[MAX_WIDTH][MAX_HEIGHT] = {{0}};

    // Initialize the map
    for (int i = 0; i < MAX_WIDTH; i++)
    {
        for (int j = 0; j < MAX_HEIGHT; j++)
        {
            map[i][j] = 0;
        }
    }

    // Place the player in the center of the map
    map[x][y] = 2;

    // Game loop
    while (1)
    {
        // Display the map
        for (int i = 0; i < MAX_WIDTH; i++)
        {
            for (int j = 0; j < MAX_HEIGHT; j++)
            {
                printf("%c ", map[i][j] == 0 ? '.' : map[i][j] == 2 ? 'P' : '#');
            }
            printf("\n");
        }

        // Move the player
        switch (direction)
        {
            case 1:
                y--;
                break;
            case 2:
                x++;
                break;
            case 3:
                y++;
                break;
            case 4:
                x--;
                break;
        }

        // Check if the player has hit a wall
        if (map[x][y] == 1)
        {
            direction = 0;
            printf("Game Over! Your score is: %d", score);
            break;
        }

        // Increment the score
        score++;

        // Sleep for 0.5 seconds
        sleep(0.5);
    }

    return 0;
}