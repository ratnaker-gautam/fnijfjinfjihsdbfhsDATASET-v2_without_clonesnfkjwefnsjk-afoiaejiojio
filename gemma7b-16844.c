//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

int main()
{
    // Game variables
    int x1 = WIDTH / 2, y1 = HEIGHT - 1, x2 = WIDTH - 1, y2 = 0, ball_x = WIDTH / 2, ball_y = HEIGHT / 2, speed_x = 1, speed_y = 1, score_1 = 0, score_2 = 0;

    // Initialize the random number generator
    srand(time(NULL));

    // Game loop
    while (score_1 < 5 && score_2 < 5)
    {
        // Draw the game board
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x1 && y == y1)
                {
                    printf("O");
                }
                else if (x == x2 && y == y2)
                {
                    printf("O");
                }
                else if (x == ball_x && y == ball_y)
                {
                    printf("X");
                }
                else
                {
                    printf(".");
                }
            }
            printf("\n");
        }

        // Move the ball
        ball_x += speed_x;
        ball_y += speed_y;

        // Check if the ball has hit a wall
        if (ball_x >= WIDTH - 1 || ball_x <= 0)
        {
            speed_x *= -1;
        }
        if (ball_y >= HEIGHT - 1)
        {
            speed_y *= -1;
            score_1++;
        }

        // AI opponent's move
        if (ball_x > x2)
        {
            x2 = ball_x - 1;
            y2 = rand() % (HEIGHT - 1);
        }

        // Check if the ball has hit the paddle
        if (ball_x == x1 && ball_y >= y1 && ball_y <= y1 + 1)
        {
            speed_x *= -1;
        }
        if (ball_x == x2 && ball_y >= y2 && ball_y <= y2 + 1)
        {
            speed_x *= -1;
        }

        // Sleep for 0.05 seconds
        sleep(0.05);
    }

    // Game over screen
    system("clear");
    printf("Game Over!\n");
    printf("Score: %d - %d\n", score_1, score_2);

    return 0;
}