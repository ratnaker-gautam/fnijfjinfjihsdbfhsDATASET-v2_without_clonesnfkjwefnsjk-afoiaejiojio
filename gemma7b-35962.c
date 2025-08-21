//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: beginner-friendly
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 5
#define HEIGHT 5

int main()
{

    // Game variables
    int x = WIDTH / 2;
    int y = HEIGHT - 1;
    char direction = 'r';
    int speed = 1;
    int ball_x = 0;
    int ball_y = 0;

    // Initialize the game
    srand(time(NULL));

    // Game loop
    while (!ball_x || ball_y)
    {
        // Draw the game board
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                if (j == ball_x && i == ball_y)
                {
                    printf("O ");
                }
                else if (i == y && j >= x - speed && j <= x + speed)
                {
                    printf("X ");
                }
                else
                {
                    printf(". ");
                }
            }
            printf("\n");
        }

        // Move the ball
        switch (direction)
        {
            case 'r':
                ball_x++;
                break;
            case 'l':
                ball_x--;
                break;
            case 'u':
                ball_y--;
                break;
            case 'd':
                ball_y++;
                break;
        }

        // Check if the ball has hit a wall
        if (ball_x >= WIDTH - 1 || ball_x <= 0)
        {
            direction = 'l';
        }
        if (ball_y >= HEIGHT - 1)
        {
            direction = 'u';
        }

        // Sleep for a while
        sleep(speed);
    }

    // Game over
    printf("Game over!");

    return 0;
}