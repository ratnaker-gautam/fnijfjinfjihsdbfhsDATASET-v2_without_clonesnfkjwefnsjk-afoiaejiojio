//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

int main()
{
    // Board setup
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                                 {0, 1, 1, 0, 0},
                                 {0, 1, 1, 0, 0},
                                 {0, 0, 0, 0, 0},
                                 {0, 0, 0, 0, 0}};

    // Ball position and direction
    int ball_x = 2;
    int ball_y = 2;
    int ball_dx = 1;
    int ball_dy = 1;

    // Game loop
    while (!board[ball_y][ball_x])
    {
        // Move the ball
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check if the ball has hit a wall
        if (ball_x < 0 || ball_x >= BOARD_SIZE)
        {
            ball_dx *= -1;
        }
        if (ball_y < 0 || ball_y >= BOARD_SIZE)
        {
            ball_dy *= -1;
        }

        // Draw the board
        for (int y = 0; y < BOARD_SIZE; y++)
        {
            for (int x = 0; x < BOARD_SIZE; x++)
            {
                printf("%d ", board[y][x]);
            }
            printf("\n");
        }

        // Update the board
        board[ball_y][ball_x] = BALL_SIZE;
    }

    // Game over
    printf("Game over!");

    return 0;
}