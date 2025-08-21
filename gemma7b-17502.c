//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 48
#define PADDLE_WIDTH 8
#define PADDLE_HEIGHT 20

int main()
{
    int x_pos = WIDTH / 2;
    int y_pos = HEIGHT - PADDLE_HEIGHT - 1;
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int direction = 1;
    int score = 0;

    // Initialize the AI opponent
    int ai_x = WIDTH - PADDLE_WIDTH - 1;
    int ai_y = HEIGHT - PADDLE_HEIGHT - 1;
    int ai_direction = -1;

    // Game loop
    while (1)
    {
        // Display the game board
        system("clear");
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
                    printf("P ");
                }
                else if (x == ai_x && y == ai_y)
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
        if (ball_x >= WIDTH - 1)
        {
            direction = -1;
            score++;
        }
        else if (ball_x <= 0)
        {
            direction = 1;
            score++;
        }

        // Move the paddle
        if (ai_direction == -1)
        {
            ai_y--;
            if (ai_y <= 0)
            {
                ai_direction = 1;
            }
        }
        else
        {
            ai_y++;
            if (ai_y >= HEIGHT - PADDLE_HEIGHT - 1)
            {
                ai_direction = -1;
            }
        }

        // Check if the ball has hit the paddle
        if (ball_x >= x_pos && ball_x <= x_pos + PADDLE_WIDTH && ball_y == y_pos)
        {
            direction = -direction;
        }

        // Check if the game is over
        if (score == 5)
        {
            printf("Game Over! You win!");
            break;
        }
    }

    return 0;
}