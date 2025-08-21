//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define BALL_SIZE 2

int main()
{
    // Initialize the game grid
    int grid[GRID_SIZE][GRID_SIZE] = {{0, 0, 0, 0, 0},
                                {0, 1, 1, 1, 0},
                                {0, 1, 1, 1, 0},
                                {0, 1, 1, 1, 0},
                                {0, 0, 0, 0, 0}};

    // Initialize the ball position
    int ball_x = 2;
    int ball_y = 2;

    // Initialize the ball direction
    int ball_dx = 1;
    int ball_dy = 1;

    // Initialize the clock
    clock_t start_time = clock();

    // Game loop
    while (!grid[ball_y][ball_x] && clock() - start_time < 60000)
    {
        // Move the ball
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check if the ball has hit a wall
        if (ball_x == 0 || ball_x == GRID_SIZE - 1)
        {
            ball_dx *= -1;
        }

        if (ball_y == 0 || ball_y == GRID_SIZE - 1)
        {
            ball_dy *= -1;
        }

        // Update the grid
        grid[ball_y][ball_x] = 1;
    }

    // Game over
    printf("Game over!");

    return 0;
}