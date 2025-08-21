//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

int main()
{
    int x1 = WIDTH / 2, y1 = HEIGHT / 2, x2 = WIDTH - 1, y2 = HEIGHT - 1, ball_x = WIDTH / 2, ball_y = HEIGHT / 2, direction = 1;
    char board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            board[i][j] = ' ';
        }
    }

    board[y1][x1] = 'O';
    board[y2][x2] = 'O';
    board[ball_y][ball_x] = '*';

    srand(time(NULL));

    while (1)
    {
        int move = rand() % 2;

        switch (move)
        {
            case 0:
                direction = -1;
                break;
            case 1:
                direction = 1;
                break;
        }

        ball_x += direction * 2;

        if (ball_x <= 0 || ball_x >= WIDTH - 1)
        {
            direction *= -1;
        }

        if (board[ball_y][ball_x] == 'O')
        {
            ball_y--;
        }

        board[ball_y][ball_x] = '*';

        for (int i = 0; i < HEIGHT; i++)
        {
            for (int j = 0; j < WIDTH; j++)
            {
                printf("%c ", board[i][j]);
            }

            printf("\n");
        }

        if (ball_y == y1 || ball_y == y2)
        {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}