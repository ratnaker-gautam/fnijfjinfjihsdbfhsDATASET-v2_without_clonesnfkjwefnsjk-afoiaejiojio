//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define BALL_SIZE 5
#define PADDLE_SIZE 20

// Define the ball position and direction
int ball_x = BOARD_SIZE / 2;
int ball_y = BOARD_SIZE - 1;
int ball_dx = -1;
int ball_dy = -1;

// Define the paddle position
int paddle_x = 0;
int paddle_y = BOARD_SIZE - 1;

// Define the paddle speed
int paddle_dx = 0;
int paddle_dy = 0;

void draw_board()
{
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            if (x == ball_x && y == ball_y)
            {
                printf("O ");
            }
            else if (x == paddle_x && y == paddle_y)
            {
                printf("P ");
            }
            else
            {
                printf("  ");
            }
        }

        printf("\n");
    }
}

void move_ball()
{
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x < 0 || ball_x >= BOARD_SIZE)
    {
        ball_dx *= -1;
    }

    if (ball_y < 0)
    {
        ball_dy *= -1;
    }
}

void move_paddle()
{
    paddle_x += paddle_dx;

    if (paddle_x < 0)
    {
        paddle_x = 0;
    }

    if (paddle_x >= BOARD_SIZE - PADDLE_SIZE)
    {
        paddle_x = BOARD_SIZE - PADDLE_SIZE;
    }
}

int main()
{
    srand(time(NULL));

    while (1)
    {
        draw_board();
        move_ball();
        move_paddle();

        if (ball_y == paddle_y && ball_x >= paddle_x && ball_x <= paddle_x + PADDLE_SIZE)
        {
            ball_dx *= -1;
            printf("Game Over!\n");
            break;
        }

        sleep(0.05);
    }

    return 0;
}