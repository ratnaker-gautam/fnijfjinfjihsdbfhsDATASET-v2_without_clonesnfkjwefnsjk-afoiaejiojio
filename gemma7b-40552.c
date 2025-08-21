//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define invader_WIDTH 5
#define invader_HEIGHT 3

#define invader_SPEED 5

int main()
{
    // Declare variables
    int x = 0, y = 0, dx = invader_SPEED, dy = 1, score = 0, game_over = 0;
    char board[SCREEN_WIDTH][SCREEN_HEIGHT] = {{0}};

    // Initialize the board
    for (int i = 0; i < SCREEN_WIDTH; i++)
    {
        for (int j = 0; j < SCREEN_HEIGHT; j++)
        {
            board[i][j] = '#';
        }
    }

    // Place the invader
    board[x][y] = 'I';

    // Game loop
    while (!game_over)
    {
        // Move the invader
        x += dx;
        y += dy;

        // Check if the invader has reached the edge of the screen
        if (x >= SCREEN_WIDTH - invader_WIDTH || x < 0)
        {
            dx = -dx;
        }

        // Check if the invader has reached the bottom of the screen
        if (y >= SCREEN_HEIGHT - invader_HEIGHT)
        {
            dy = -dy;
        }

        // Draw the board
        for (int i = 0; i < SCREEN_WIDTH; i++)
        {
            for (int j = 0; j < SCREEN_HEIGHT; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Check if the invader has collided with the border
        if (board[x][y] == '#')
        {
            game_over = 1;
        }

        // Increment the score
        score++;
    }

    // Game over message
    printf("Game Over! Your score is: %d", score);

    return 0;
}