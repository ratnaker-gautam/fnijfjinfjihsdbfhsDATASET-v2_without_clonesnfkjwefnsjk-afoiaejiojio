//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 20

int main()
{
    // Game board
    int board[WIDTH][HEIGHT] = {0};

    // Pac-Man position
    int pac_x = 0;
    int pac_y = 0;

    // Food position
    int food_x = WIDTH - 1;
    int food_y = HEIGHT - 1;

    // Direction
    int dir_x = 1;
    int dir_y = 0;

    // Game loop
    while (!board[pac_x][pac_y])
    {
        // Move Pac-Man
        pac_x += dir_x;
        pac_y += dir_y;

        // Eat food if Pac-Man is on it
        if (pac_x == food_x && pac_y == food_y)
        {
            board[pac_x][pac_y] = 1;
            food_x = rand() % WIDTH;
            food_y = rand() % HEIGHT;
        }

        // Draw the board
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                printf("%c ", board[x][y] ? '#' : '.');
            }
            printf("\n");
        }

        // Pause the game
        sleep(1);
    }

    // Game over
    printf("Game over!");

    return 0;
}