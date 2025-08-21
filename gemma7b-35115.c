//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10

int main()
{
    // Game grid
    int grid[ROWS][COLS] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 1, 1, 1, 1, 0, 0, 0, 0, 0},
                              {0, 1, 1, 1, 1, 1, 0, 0, 0, 0},
                              {0, 1, 1, 1, 1, 1, 1, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Player paddle
    int paddle_x = 3;
    int paddle_y = ROWS - 1;

    // Alien invaders
    int aliens_x = 0;
    int aliens_y = 0;
    int alien_speed = 1;

    // Game loop
    int game_over = 0;
    while (!game_over)
    {
        // Draw the game grid
        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0; c < COLS; c++)
            {
                printf("%c ", grid[r][c]);
            }
            printf("\n");
        }

        // Move the paddle
        char direction = getchar();
        switch (direction)
        {
            case 'a':
                paddle_x--;
                break;
            case 'd':
                paddle_x++;
                break;
            default:
                break;
        }

        // Check if the paddle has reached the edge of the screen
        if (paddle_x < 0)
        {
            paddle_x = 0;
        }
        else if (paddle_x >= COLS - 1)
        {
            paddle_x = COLS - 1;
        }

        // Move the aliens
        aliens_x += alien_speed;
        if (aliens_x >= COLS - 1)
        {
            aliens_y++;
            aliens_x = 0;
        }

        // Check if the aliens have reached the paddle
        if (aliens_y == paddle_y && aliens_x >= paddle_x && aliens_x < paddle_x + 1)
        {
            game_over = 1;
        }

        // Update the game grid
        grid[aliens_y][aliens_x] = 1;
    }

    // Game over message
    printf("Game over!\n");

    return 0;
}