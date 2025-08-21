//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 64
#define HEIGHT 32

int main()
{
    int x_paddle = WIDTH / 2;
    int y_paddle = HEIGHT - 1;
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int direction = 1;

    // AI opponent
    int ai_paddle_y = HEIGHT - 1;

    // Game loop
    while (1)
    {
        // Draw the game area
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == ball_x && y == ball_y)
                {
                    printf("O");
                }
                else if (x == x_paddle && y == y_paddle)
                {
                    printf("P");
                }
                else if (x == ai_paddle_y && y == HEIGHT - 1)
                {
                    printf("A");
                }
                else
                {
                    printf(".");
                }
            }
            printf("\n");
        }

        // Move the ball
        ball_x += direction;

        // If the ball hits the wall, change direction
        if (ball_x >= WIDTH - 1 || ball_x <= 0)
        {
            direction *= -1;
        }

        // Move the paddle
        if (ball_x - x_paddle > 0)
        {
            x_paddle++;
        }
        else if (ball_x - x_paddle < 0)
        {
            x_paddle--;
        }

        // AI move
        if (ball_y >= ai_paddle_y)
        {
            ai_paddle_y--;
        }
        else if (ball_y <= ai_paddle_y)
        {
            ai_paddle_y++;
        }

        // Sleep for a while
        sleep(0.05);
    }

    return 0;
}