//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 10

#define BALL_SIZE 10

int main()
{
    int x, y, ball_x, ball_y, paddle_x, paddle_y, score_a = 0, score_b = 0;
    char board[HEIGHT][WIDTH];

    // Initialize the board
    for (x = 0; x < WIDTH; x++)
    {
        for (y = 0; y < HEIGHT; y++)
        {
            board[y][x] = ' ';
        }
    }

    // Place the paddles
    paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle_y = HEIGHT - PADDLE_HEIGHT - 1;

    ball_x = WIDTH / 2 - BALL_SIZE / 2;
    ball_y = 0;

    // Game loop
    while (score_a < 5 && score_b < 5)
    {
        // Move the ball
        ball_x += rand() % 2 - 1;
        ball_y++;

        // Check if the ball has hit a paddle
        if (ball_x >= paddle_x && ball_x <= paddle_x + PADDLE_WIDTH && ball_y >= paddle_y)
        {
            // Ball has hit the paddle, so change direction
            ball_x *= -1;
        }

        // Check if the ball has reached the edge of the board
        if (ball_x < 0 || ball_x >= WIDTH)
        {
            // Ball has reached the edge, so increment the score
            score_a++;
            ball_x = WIDTH / 2 - BALL_SIZE / 2;
            ball_y = 0;
        }

        // Draw the board
        for (x = 0; x < WIDTH; x++)
        {
            for (y = 0; y < HEIGHT; y++)
            {
                if (x == ball_x && y == ball_y)
                {
                    board[y][x] = 'O';
                }
                else if (x == paddle_x && y == paddle_y)
                {
                    board[y][x] = '|';
                }
                else
                {
                    board[y][x] = ' ';
                }
            }
        }

        // Print the board
        for (x = 0; x < WIDTH; x++)
        {
            for (y = 0; y < HEIGHT; y++)
            {
                printf("%c ", board[y][x]);
            }
            printf("\n");
        }

        // Pause the game
        sleep(1);
    }

    // Game over!
    printf("Game over! Score: %d - %d", score_a, score_b);

    return 0;
}