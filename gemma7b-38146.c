//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

#define LEFT_WALL 0
#define RIGHT_WALL WIDTH - 1
#define TOP_WALL 0
#define BOTTOM_WALL HEIGHT - 1

int main()
{
    // Game variables
    int x = 2, y = 2, direction = 1, speed = 1;
    int board[WIDTH][HEIGHT] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    board[x][y] = 1;

    // Game loop
    while (!board[x][y] || direction != 0)
    {
        switch (direction)
        {
            case 1: // Right
                x++;
                break;
            case 2: // Down
                y++;
                break;
            case 3: // Left
                x--;
                break;
            case 4: // Up
                y--;
                break;
        }

        // Check if the ball has hit a wall
        if (x == LEFT_WALL || x == RIGHT_WALL)
        {
            direction = (direction == 1) ? 3 : 1;
        }
        if (y == TOP_WALL || y == BOTTOM_WALL)
        {
            direction = (direction == 2) ? 4 : 2;
        }

        // Update the board
        board[x][y] = 1;

        // Sleep
        sleep(speed);
    }

    // Game over
    printf("Game over!\n");

    return 0;
}