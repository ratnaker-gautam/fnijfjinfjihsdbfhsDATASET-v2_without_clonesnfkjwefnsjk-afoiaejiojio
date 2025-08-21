//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 5
#define MAX_HEIGHT 5

int main()
{
    // Game board
    char board[MAX_WIDTH][MAX_HEIGHT] = {{'-', '-', '-', '-', '-'},
                                {'-', 'O', 'O', '-', '-'},
                                {'-', 'O', 'O', 'O', '-'},
                                {'-', '-', '-', '-', '-'},
                                {'-', '-', '-', '-', '-'}};

    // Player's position
    int x = 0;
    int y = 0;

    // Ball's position
    int ball_x = 2;
    int ball_y = 2;

    // Game loop
    while (!board[ball_x][ball_y] && x < MAX_WIDTH && y < MAX_HEIGHT)
    {
        // Move the ball
        ball_x++;
        ball_y--;

        // Check if the ball has reached a border
        if (ball_x == MAX_WIDTH - 1)
        {
            ball_x = MAX_WIDTH - 1;
            ball_y++;
        }
        else if (ball_x == 0)
        {
            ball_x = 0;
            ball_y++;
        }
        else if (ball_y == MAX_HEIGHT - 1)
        {
            ball_x = MAX_WIDTH / 2;
            ball_y = MAX_HEIGHT - 1;
        }

        // Draw the board
        for (int i = 0; i < MAX_WIDTH; i++)
        {
            for (int j = 0; j < MAX_HEIGHT; j++)
            {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        // Update the player's position
        board[x][y] = 'O';

        // Sleep for a while
        sleep(1);
    }

    // Game over
    printf("Game over!");

    return 0;
}