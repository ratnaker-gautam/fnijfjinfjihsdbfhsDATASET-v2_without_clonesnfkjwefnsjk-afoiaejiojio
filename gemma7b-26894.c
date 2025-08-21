//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 20

int main()
{
    system("clear");
    system("color 0");

    int x = 0, y = 0, ball_x = WIDTH / 2, ball_y = HEIGHT - 1, direction = 1;

    char board[WIDTH][HEIGHT] = { 0 };

    board[ball_x][ball_y] = 'O';

    while (1)
    {
        system("cls");
        draw_board(board);

        switch (direction)
        {
            case 1:
                ball_y--;
                break;
            case 2:
                ball_x++;
                break;
            case 3:
                ball_y++;
                break;
            case 4:
                ball_x--;
                break;
        }

        if (board[ball_x][ball_y] == '#')
        {
            direction = 0;
        }

        if (ball_x == WIDTH - 1)
        {
            direction = 2;
        }

        if (ball_x == 0)
        {
            direction = 4;
        }

        if (ball_y == 0)
        {
            direction = 1;
        }

        if (ball_y == HEIGHT - 1)
        {
            direction = 3;
        }

        if (direction == 0)
        {
            printf("Game Over!");
            break;
        }

        sleep(0.1);
    }

    return 0;
}

void draw_board(char board[WIDTH][HEIGHT])
{
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            printf("%c ", board[x][y]);
        }

        printf("\n");
    }
}