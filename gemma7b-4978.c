//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

int main()
{
    // Define the board
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                                {0, 1, 1, 1, 0},
                                {0, 1, 1, 1, 0},
                                {0, 1, 1, 1, 0},
                                {0, 0, 0, 0, 0}};

    // Define the ball position
    int ball_x = 2;
    int ball_y = 2;

    // Define the direction of the ball
    int ball_dx = 1;
    int ball_dy = -1;

    // Game loop
    while (!board[ball_x][ball_y])
    {
        // Update the ball position
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Draw the board
        for (int i = 0; i < BOARD_SIZE; i++)
        {
            for (int j = 0; j < BOARD_SIZE; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Check if the ball has hit a wall
        if (ball_x == 0 || ball_x == BOARD_SIZE - 1)
        {
            ball_dx *= -1;
        }
        if (ball_y == 0 || ball_y == BOARD_SIZE - 1)
        {
            ball_dy *= -1;
        }

        // Sleep for a while
        sleep(1);
    }

    // Game over
    printf("Game over!");

    return 0;
}