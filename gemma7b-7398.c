//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

#define BALL_X 2
#define BALL_Y 2

#define PADDLE_X 0
#define PADDLE_Y 0

#define PADDLE_WIDTH 80
#define PADDLE_HEIGHT 10

int main()
{
    // Game variables
    int ball_x = BALL_X;
    int ball_y = BALL_Y;
    int paddle_x = PADDLE_X;
    int paddle_y = PADDLE_Y;
    int direction = 1;

    // Game loop
    while (1)
    {
        // Draw the game board
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == ball_x && y == ball_y)
                {
                    printf("O ");
                }
                else if (x == paddle_x && y == paddle_y)
                {
                    printf("P ");
                }
                else
                {
                    printf(". ");
                }
            }

            printf("\n");
        }

        // Move the ball
        ball_x += direction;

        // Check if the ball has reached the edge of the board
        if (ball_x >= WIDTH - 1 || ball_x <= 0)
        {
            direction *= -1;
        }

        // Move the paddle
        if (ball_x - ball_y > 0)
        {
            paddle_x++;
        }
        else
        {
            paddle_x--;
        }

        // Check if the paddle has reached the edge of the board
        if (paddle_x >= WIDTH - PADDLE_WIDTH - 1 || paddle_x <= 0)
        {
            direction = -direction;
        }

        // Sleep for 50 milliseconds
        sleep(50);
    }

    return 0;
}