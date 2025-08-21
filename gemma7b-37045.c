//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: detailed
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define HEIGHT 6
#define WIDTH 8

int main()
{
    // Initialize the game variables
    int x1 = WIDTH / 2;
    int y1 = HEIGHT - 1;
    int x2 = WIDTH - 1;
    int y2 = 0;
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int direction = 1;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (1)
    {
        // Draw the game board
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x1 && y == y1)
                {
                    printf("O ");
                }
                else if (x == x2 && y == y2)
                {
                    printf("O ");
                }
                else if (x == ball_x && y == ball_y)
                {
                    printf("B ");
                }
                else
                {
                    printf(". ");
                }
            }
            printf("\n");
        }

        // Move the ball
        ball_x += direction * 2;
        if (ball_x >= WIDTH - 1 || ball_x <= 0)
        {
            direction *= -1;
        }

        // Move the paddles
        if (ball_y > y1)
        {
            y1++;
        }
        if (ball_y < y2)
        {
            y2--;
        }

        // Check if the ball has hit a paddle
        if (ball_x == x1 && ball_y == y1)
        {
            direction *= -1;
        }
        else if (ball_x == x2 && ball_y == y2)
        {
            direction *= -1;
        }

        // Sleep for a bit
        sleep(0.1);
    }

    return 0;
}