//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 10

#define BALL_SIZE 5

int main()
{
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT - 1;
    int dx_ball = 1;
    int dy_ball = -1;
    int x_paddle1 = 0;
    int y_paddle1 = HEIGHT - PADDLE_HEIGHT - 1;
    int x_paddle2 = WIDTH - PADDLE_WIDTH - 1;
    int y_paddle2 = HEIGHT - PADDLE_HEIGHT - 1;
    int score1 = 0;
    int score2 = 0;

    char board[HEIGHT][WIDTH] = {0};

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            board[i][j] = ' ';
        }
    }

    board[y_ball][x_ball] = 'o';
    board[y_paddle1][x_paddle1] = 'P';
    board[y_paddle2][x_paddle2] = 'P';

    time_t t = time(NULL);

    while (!score1 || !score2)
    {
        time_t start = time(NULL);

        // Ball movement
        x_ball += dx_ball;
        y_ball += dy_ball;

        // Paddle movement
        if (board[y_paddle1][x_paddle1] == 'P')
        {
            int direction = rand() % 2;

            if (direction == 0)
            {
                y_paddle1--;
            }
            else
            {
                y_paddle1++;
            }
        }

        // Ball collision with paddle
        if (board[y_ball][x_ball] == 'P')
        {
            dx_ball *= -1;
            board[y_ball][x_ball] = ' ';
        }

        // Ball reaches the border
        if (x_ball >= WIDTH - BALL_SIZE || x_ball <= BALL_SIZE)
        {
            dx_ball *= -1;
        }

        if (y_ball <= 0)
        {
            dy_ball *= -1;
            score1++;
        }

        // Draw the board
        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                printf("%c ", board[i][j]);
            }

            printf("\n");
        }

        printf("Score 1: %d, Score 2: %d\n", score1, score2);

        time_t end = time(NULL);

        if (end - start < 1)
        {
            sleep(1 - (end - start));
        }
    }

    return 0;
}