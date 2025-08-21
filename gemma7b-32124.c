//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SIZE 5
#define BALL_SPEED 3
#define PADDLE_SPEED 2

#define LEFT_PADDLE_X 0
#define RIGHT_PADDLE_X 1024 - MAX_PADDLE_SIZE - 1

#define BALL_Y 512

void draw_paddle(int x, int y, int size)
{
    for (int i = x; i < x + size; i++)
    {
        for (int j = y; j < y + 20; j++)
        {
            printf("%c", '*');
        }
        printf("\n");
    }
}

void draw_ball(int x, int y)
{
    printf("%c", 'o');
    printf("(%d, %d)\n", x, y);
}

int main()
{
    srand(time(NULL));

    int left_paddle_y = 0;
    int right_paddle_y = MAX_PADDLE_SIZE - 1;

    int ball_x = rand() % RIGHT_PADDLE_X;
    int ball_y = BALL_Y;

    char direction = 'r';

    while (1)
    {
        draw_paddle(LEFT_PADDLE_X, left_paddle_y, MAX_PADDLE_SIZE);
        draw_paddle(RIGHT_PADDLE_X, right_paddle_y, MAX_PADDLE_SIZE);
        draw_ball(ball_x, ball_y);

        switch (direction)
        {
            case 'r':
                ball_x++;
                break;
            case 'l':
                ball_x--;
                break;
            case 'u':
                ball_y--;
                break;
            case 'd':
                ball_y++;
                break;
        }

        if (ball_x >= RIGHT_PADDLE_X)
        {
            direction = 'l';
            ball_x = RIGHT_PADDLE_X - MAX_BALL_SIZE - 1;
        }
        else if (ball_x <= LEFT_PADDLE_X)
        {
            direction = 'r';
            ball_x = LEFT_PADDLE_X + MAX_BALL_SIZE + 1;
        }

        if (ball_y <= 0)
        {
            direction = 'u';
            ball_y = 0;
        }
        else if (ball_y >= MAX_PADDLE_SIZE - 1)
        {
            direction = 'd';
            ball_y = MAX_PADDLE_SIZE - 1;
        }

        if (ball_x == LEFT_PADDLE_X && ball_y == left_paddle_y)
        {
            printf("Left paddle won!");
            break;
        }
        else if (ball_x == RIGHT_PADDLE_X && ball_y == right_paddle_y)
        {
            printf("Right paddle won!");
            break;
        }

        sleep(0.05);
    }

    return 0;
}