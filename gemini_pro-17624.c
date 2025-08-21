//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main()
{
    char grid[HEIGHT][WIDTH];
    int player_x, player_y;
    int invaders_x, invaders_y;
    int invaders_dx, invaders_dy;
    int score;
    int level;
    int game_over;

    // Initialize the game
    srand(time(NULL));
    player_x = WIDTH / 2;
    player_y = HEIGHT - 1;
    invaders_x = 0;
    invaders_y = 0;
    invaders_dx = 1;
    invaders_dy = 0;
    score = 0;
    level = 1;
    game_over = 0;

    // Main game loop
    while (!game_over)
    {
        // Clear the screen
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                grid[i][j] = ' ';
            }
        }

        // Draw the player
        grid[player_y][player_x] = '>';

        // Draw the invaders
        for (int i = 0; i < level; i++)
        {
            for (int j = 0; j < level; j++)
            {
                grid[invaders_y + i][invaders_x + j] = 'O';
            }
        }

        // Update the invaders' position
        invaders_x += invaders_dx;
        invaders_y += invaders_dy;

        // Check for collisions between the player and the invaders
        for (int i = 0; i < level; i++)
        {
            for (int j = 0; j < level; j++)
            {
                if (grid[invaders_y + i][invaders_x + j] == 'O' && grid[player_y][player_x] == '>')
                {
                    game_over = 1;
                }
            }
        }

        // Check for collisions between the invaders and the edges of the screen
        if (invaders_x < 0 || invaders_x + level > WIDTH)
        {
            invaders_dx = -invaders_dx;
        }
        if (invaders_y < 0 || invaders_y + level > HEIGHT)
        {
            invaders_dy = -invaders_dy;
        }

        // Draw the grid
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                printf("%c", grid[i][j]);
            }
            printf("\n");
        }

        // Update the score
        score += 100;

        // Update the level
        level += 1;

        // Check for game over
        if (game_over)
        {
            printf("Game over! Your score was %d.\n", score);
        }
    }

    return 0;
}