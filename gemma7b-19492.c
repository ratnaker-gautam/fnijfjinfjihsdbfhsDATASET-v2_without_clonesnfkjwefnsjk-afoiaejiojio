//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 32
#define PADDLE_SIZE 10
#define BALL_SIZE 5

int main()
{
    int x_paddle1 = WIDTH / 2 - PADDLE_SIZE / 2;
    int y_paddle1 = HEIGHT - 10;
    int x_paddle2 = WIDTH / 2 - PADDLE_SIZE / 2;
    int y_paddle2 = 0;
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int ball_dx = 1;
    int ball_dy = -1;
    int score1 = 0;
    int score2 = 0;
    char game_over = 'n';

    srand(time(NULL));

    while (!game_over)
    {
        system("clear");
        draw_board(x_paddle1, y_paddle1, x_paddle2, y_paddle2, ball_x, ball_y);

        if (ball_x >= WIDTH - BALL_SIZE || ball_x <= 0)
        {
            ball_dx *= -1;
        }

        if (ball_y >= HEIGHT - BALL_SIZE || ball_y <= 0)
        {
            ball_dy *= -1;
        }

        ball_x += ball_dx * 0.05;
        ball_y += ball_dy * 0.05;

        if (ball_x >= x_paddle1 && ball_x <= x_paddle1 + PADDLE_SIZE && ball_y >= y_paddle1)
        {
            ball_dx *= -1;
        }

        if (ball_x >= x_paddle2 && ball_x <= x_paddle2 + PADDLE_SIZE && ball_y <= y_paddle2)
        {
            ball_dx *= -1;
        }

        if (ball_x >= WIDTH)
        {
            score1++;
            game_over = 'y';
        }

        if (ball_x <= 0)
        {
            score2++;
            game_over = 'y';
        }

        sleep(0.1);
    }

    system("clear");
    draw_board(x_paddle1, y_paddle1, x_paddle2, y_paddle2, ball_x, ball_y);
    printf("Game Over!\n");
    printf("Score: %d - %d\n", score1, score2);

    return 0;
}

void draw_board(int x_paddle1, int y_paddle1, int x_paddle2, int y_paddle2, int ball_x, int ball_y)
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            if (j >= x_paddle1 && j <= x_paddle1 + PADDLE_SIZE && i == y_paddle1)
            {
                printf("+");
            }
            else if (j >= x_paddle2 && j <= x_paddle2 + PADDLE_SIZE && i == y_paddle2)
            {
                printf("+");
            }
            else if (j == ball_x && i == ball_y)
            {
                printf("o");
            }
            else
            {
                printf(" ");
            }
        }

        printf("\n");
    }
}