//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 60
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100

#define BALL_SIZE 5

int main()
{
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT / 2;
    int dx_ball = 1;
    int dy_ball = 1;

    int x_paddle_left = 0;
    int y_paddle_left = HEIGHT - PADDLE_HEIGHT;

    int x_paddle_right = WIDTH - PADDLE_WIDTH;
    int y_paddle_right = HEIGHT - PADDLE_HEIGHT;

    int score_left = 0;
    int score_right = 0;

    time_t t = time(NULL);
    srand(t);

    while (score_left < 11 && score_right < 11)
    {
        // Update ball position
        x_ball += dx_ball * 0.05;
        y_ball += dy_ball * 0.05;

        // Check if the ball has hit a paddle
        if (x_ball >= x_paddle_right - BALL_SIZE / 2 && y_ball >= y_paddle_right)
        {
            dx_ball *= -1;
            score_right++;
        }
        else if (x_ball <= x_paddle_left + BALL_SIZE / 2 && y_ball >= y_paddle_left)
        {
            dx_ball *= -1;
            score_left++;
        }

        // Update paddle position
        if (y_ball >= y_paddle_left)
        {
            y_paddle_left = y_ball - PADDLE_HEIGHT;
        }
        else if (y_ball <= y_paddle_right)
        {
            y_paddle_right = y_ball;
        }

        // Draw the game
        system("clear");
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                if (x == x_ball && y == y_ball)
                {
                    printf("O ");
                }
                else if (x == x_paddle_left && y == y_paddle_left)
                {
                    printf("P ");
                }
                else if (x == x_paddle_right && y == y_paddle_right)
                {
                    printf("P ");
                }
                else
                {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Print the score
        printf("Score: Left: %d, Right: %d\n", score_left, score_right);

        // Sleep
        sleep(1);
    }

    // End the game
    system("clear");
    printf("Game over! Final score: Left: %d, Right: %d\n", score_left, score_right);

    return 0;
}