//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define BALL_SIZE 10
#define PADDLE_SIZE 10

#define PADDLE_SPEED 5
#define BALL_SPEED 3

char board[HEIGHT][WIDTH] = {'#'};

int main()
{
    int x = BALL_SIZE / 2;
    int y = HEIGHT - 1;
    int dx = BALL_SPEED;
    int dy = -BALL_SPEED;
    int player_x = PADDLE_SIZE / 2;
    int player_y = HEIGHT - 1;

    board[y][x] = 'o';
    board[player_y][player_x] = 'P';

    srand(time(NULL));

    while (!board[player_y][player_x] || board[y][x] != '#')
    {
        int r = rand() % 2;
        if (r == 0)
        {
            dx = -BALL_SPEED;
        }
        else
        {
            dx = BALL_SPEED;
        }

        x += dx;
        y += dy;

        board[y][x] = 'o';

        if (x < 0)
        {
            x = 0;
            dx = BALL_SPEED;
        }
        else if (x >= WIDTH - BALL_SIZE)
        {
            x = WIDTH - BALL_SIZE - 1;
            dx = -BALL_SPEED;
        }

        if (board[y][x] == 'P')
        {
            board[y][x] = 'O';
            board[player_y][player_x] = 'P';
            player_x = BALL_SIZE / 2;
            player_y = HEIGHT - 1;
            board[player_y][player_x] = 'P';
        }

        system("clear");
        draw_board();
        sleep(0.1);
    }

    return 0;
}

void draw_board()
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%c ", board[i][j]);
        }

        printf("\n");
    }
}