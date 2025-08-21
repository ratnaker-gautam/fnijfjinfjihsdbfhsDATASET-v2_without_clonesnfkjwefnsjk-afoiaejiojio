//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SIZE 5
#define BORDER_SIZE 50

int main()
{
    int x_paddle1 = MAX_PADDLE_SIZE / 2;
    int y_paddle1 = BORDER_SIZE - MAX_PADDLE_SIZE;
    int x_paddle2 = BORDER_SIZE - MAX_PADDLE_SIZE / 2 - 1;
    int y_paddle2 = BORDER_SIZE - MAX_PADDLE_SIZE;

    int ball_x = BORDER_SIZE / 2;
    int ball_y = BORDER_SIZE / 2;
    int ball_dx = rand() % 2 - 1;
    int ball_dy = rand() % 2 - 1;

    int score1 = 0;
    int score2 = 0;

    char key;

    // Game loop
    while (score1 < 5 && score2 < 5)
    {
        // Display the game board
        system("clear");
        printf("   |   |\n");
        for (int y = 0; y < BORDER_SIZE; y++)
        {
            for (int x = 0; x < BORDER_SIZE; x++)
            {
                if (x == ball_x && y == ball_y)
                {
                    printf("O ");
                }
                else if (x == x_paddle1 && y == y_paddle1)
                {
                    printf("P ");
                }
                else if (x == x_paddle2 && y == y_paddle2)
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

        // Move the ball
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check if the ball has hit a paddle
        if (ball_x + ball_dx >= x_paddle1 && ball_x + ball_dx <= x_paddle1 + MAX_PADDLE_SIZE && ball_y == y_paddle1)
        {
            ball_dx *= -1;
        }
        else if (ball_x - ball_dx <= x_paddle2 && ball_x - ball_dx >= x_paddle2 - MAX_PADDLE_SIZE && ball_y == y_paddle2)
        {
            ball_dx *= -1;
        }

        // Check if the ball has hit the border
        if (ball_x >= BORDER_SIZE - MAX_BALL_SIZE || ball_x <= 0)
        {
            ball_dx *= -1;
        }
        if (ball_y >= BORDER_SIZE - MAX_BALL_SIZE || ball_y <= 0)
        {
            ball_dy *= -1;
        }

        // Update the score
        if (ball_x >= BORDER_SIZE - MAX_BALL_SIZE)
        {
            score1++;
        }
        if (ball_x <= 0)
        {
            score2++;
        }

        // Wait for the user to press a key
        key = getchar();
    }

    // Display the final score
    system("clear");
    printf("   |   |\n");
    for (int y = 0; y < BORDER_SIZE; y++)
    {
        for (int x = 0; x < BORDER_SIZE; x++)
        {
            printf(" ");
        }
        printf("\n");
    }

    printf("Game Over!\n");
    printf("Score: %d - %d\n", score1, score2);

    return 0;
}