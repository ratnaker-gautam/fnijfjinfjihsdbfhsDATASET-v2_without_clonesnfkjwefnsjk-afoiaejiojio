//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

void draw_invaders(int x, int y);

int main()
{
    int x, y, score = 0, game_over = 0;
    char direction = ' ';

    // Initialize the invader's position
    x = 5;
    y = 0;

    // Game loop
    while (!game_over)
    {
        // Draw the invaders
        draw_invaders(x, y);

        // Check if the invader has reached the end of the screen
        if (x >= 80)
        {
            game_over = 1;
        }

        // Move the invader
        switch (direction)
        {
            case 'a':
                x--;
                break;
            case 'd':
                x++;
                break;
            case 'w':
                y--;
                break;
            case 's':
                y++;
                break;
        }

        // Check if the invader has collided with a border
        if (x < 0 || x >= 80)
        {
            direction = 'w';
        }
        if (y < 0)
        {
            direction = 's';
        }

        // Pause the game
        sleep(0.1);
    }

    // Game over screen
    system("clear");
    printf("Game Over! Your score is: %d", score);

    return 0;
}

void draw_invaders(int x, int y)
{
    // Draw the invaders
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (x + i >= 0 && x + i < 80 && y + j >= 0)
            {
                printf("%c ", '#');
            }
            else
            {
                printf(" ");
            }
        }

        printf("\n");
    }
}