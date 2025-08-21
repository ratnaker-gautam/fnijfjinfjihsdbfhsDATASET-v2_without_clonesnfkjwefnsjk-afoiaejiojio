//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_Y 50
#define PADDLE_WIDTH 10
#define BALL_RADIUS 5
#define BALL_SPEED_X 5
#define BALL_SPEED_Y 5

int main()
{
    int score_player = 0;
    int score_ai = 0;
    char board[MAX_PADDLE_Y][PADDLE_WIDTH] = { 0 };
    int ball_x = MAX_PADDLE_Y / 2;
    int ball_y = MAX_PADDLE_Y - BALL_RADIUS - 1;
    int ball_speed_x = BALL_SPEED_X;
    int ball_speed_y = BALL_SPEED_Y;

    // Initialize the AI opponent's paddle
    board[MAX_PADDLE_Y - 1][PADDLE_WIDTH - 1] = 'o';

    // Game loop
    while (score_player < 11 && score_ai < 11)
    {
        // Draw the board
        system("clear");
        for (int y = 0; y < MAX_PADDLE_Y; y++)
        {
            for (int x = 0; x < PADDLE_WIDTH; x++)
            {
                if (board[y][x] == 'o')
                {
                    printf("o ");
                }
                else
                {
                    printf("  ");
                }
            }
            printf("\n");
        }

        // Move the ball
        ball_x += ball_speed_x * 0.1;
        ball_y += ball_speed_y * 0.1;

        // Check if the ball has hit a paddle
        if (ball_x >= PADDLE_WIDTH - BALL_RADIUS - 1 && board[ball_y][PADDLE_WIDTH - BALL_RADIUS - 1] == 'o')
        {
            ball_speed_x *= -1;
            score_ai++;
        }
        else if (ball_x <= 0 && board[ball_y][0] == 'o')
        {
            ball_speed_x *= -1;
            score_player++;
        }

        // Check if the ball has reached the boundary
        if (ball_y >= MAX_PADDLE_Y - BALL_RADIUS - 1)
        {
            ball_speed_y *= -1;
        }
        else if (ball_y <= 0)
        {
            ball_speed_y *= -1;
        }

        // Update the board
        board[ball_y][ball_x] = 'o';

        // Sleep
        sleep(0.1);
    }

    // Print the final score
    system("clear");
    printf("Game Over!\n");
    printf("Player Score: %d\n", score_player);
    printf("AI Score: %d\n", score_ai);

    return 0;
}