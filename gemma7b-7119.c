//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

int main()
{
    int x_pos = WIDTH / 2;
    int y_pos = HEIGHT - 1;
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int direction = 1;
    int score = 0;

    // Initialize AI opponent
    int ai_x_pos = WIDTH / 2;
    int ai_y_pos = HEIGHT - 1;

    // Seed random number generator
    srand(time(NULL));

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
                else if (x == x_pos && y == y_pos)
                {
                    printf("X ");
                }
                else if (x == ai_x_pos && y == ai_y_pos)
                {
                    printf("A ");
                }
                else
                {
                    printf(" ");
                }
            }

            printf("\n");
        }

        // Move the ball
        ball_x += direction * 2;
        if (ball_x >= WIDTH || ball_x <= 0)
        {
            direction *= -1;
        }

        // Move the AI opponent
        ai_move(ai_x_pos, ai_y_pos, ball_x, ball_y);

        // Check if the ball has hit the AI opponent
        if (ball_x == ai_x_pos && ball_y == ai_y_pos)
        {
            direction *= -1;
            score++;
        }

        // Check if the ball has hit the border
        if (ball_x >= WIDTH || ball_x <= 0)
        {
            printf("Game Over! Score: %d", score);
            break;
        }

        // Sleep for a while
        sleep(0.1);
    }

    return 0;
}

void ai_move(int x_pos, int y_pos, int ball_x, int ball_y)
{
    // Move the AI paddle towards the ball
    if (ball_y > y_pos)
    {
        y_pos++;
    }
    else if (ball_y < y_pos)
    {
        y_pos--;
    }
}