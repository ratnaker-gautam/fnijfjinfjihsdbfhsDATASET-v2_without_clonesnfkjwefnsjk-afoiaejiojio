//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: artistic
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

int main()
{
    int x1 = WIDTH / 2;
    int y1 = HEIGHT - 50;
    int x2 = WIDTH - 50;
    int y2 = HEIGHT / 2;

    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int ball_dx = 1;
    int ball_dy = 1;

    int score_1 = 0;
    int score_2 = 0;

    srand(time(NULL));

    while (score_1 < 5 && score_2 < 5)
    {
        // Draw the border
        for (int i = 0; i < WIDTH; i++)
        {
            for (int j = 0; j < HEIGHT; j++)
            {
                if (i == 0 || i == WIDTH - 1)
                {
                    printf("#");
                }
                else if (j == 0 || j == HEIGHT - 1)
                {
                    printf("#");
                }
                else
                {
                    printf(" ");
                }
            }

            printf("\n");
        }

        // Move the paddles
        x1 += ball_dx;
        x2 -= ball_dx;

        y1 += ball_dy;
        y2 -= ball_dy;

        // Check if the ball has hit a paddle
        if (x1 + ball_dx > WIDTH - 50)
        {
            ball_dx *= -1;
            score_1++;
        }
        else if (x2 - ball_dx < 0)
        {
            ball_dx *= -1;
            score_2++;
        }

        // Check if the ball has hit the top or bottom border
        if (ball_y < 0)
        {
            ball_dy *= -1;
        }
        else if (ball_y > HEIGHT - 50)
        {
            ball_dy *= -1;
        }

        // Update the ball's position
        ball_x += ball_dx * 0.05;
        ball_y += ball_dy * 0.05;
    }

    // Print the final score
    printf("Game Over!\n");
    printf("Score: %d - %d\n", score_1, score_2);

    return 0;
}