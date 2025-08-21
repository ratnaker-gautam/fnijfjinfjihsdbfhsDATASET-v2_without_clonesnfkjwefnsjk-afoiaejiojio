//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE];
    int ball_x = 0, ball_y = 0;
    int direction = 1;

    // Initialize the board
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            board[r][c] = 0;
        }
    }

    // Place the ball in the center
    board[ball_x][ball_y] = BALL_SIZE;

    // Game loop
    while (1)
    {
        // Move the ball
        ball_x += direction * 1;
        ball_y++;

        // Check if the ball has reached the border
        if (ball_x >= BOARD_SIZE - 1 || ball_x <= 0)
        {
            direction *= -1;
        }

        // Check if the ball has reached the bottom border
        if (ball_y >= BOARD_SIZE - 1)
        {
            // Game over
            break;
        }

        // Draw the board
        for (int r = 0; r < BOARD_SIZE; r++)
        {
            for (int c = 0; c < BOARD_SIZE; c++)
            {
                printf("%d ", board[r][c]);
            }
            printf("\n");
        }

        // Sleep for a while
        sleep(1);
    }

    return 0;
}