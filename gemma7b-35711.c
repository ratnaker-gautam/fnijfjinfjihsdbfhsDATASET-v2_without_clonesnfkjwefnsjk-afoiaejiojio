//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0}};

    int ball_x = 2;
    int ball_y = 1;
    int direction = 1;

    while (1)
    {
        switch (direction)
        {
            case 1:
                ball_x++;
                break;
            case 2:
                ball_x--;
                break;
            case 3:
                ball_y++;
                break;
            case 4:
                ball_y--;
                break;
        }

        if (board[ball_y][ball_x] == 1)
        {
            direction *= -1;
        }

        board[ball_y][ball_x] = 2;

        for (int y = 0; y < BOARD_SIZE; y++)
        {
            for (int x = 0; x < BOARD_SIZE; x++)
            {
                printf("%d ", board[y][x]);
            }
            printf("\n");
        }

        if (ball_x == BOARD_SIZE - 1 || ball_x == 0)
        {
            direction *= -1;
        }

        if (ball_y == BOARD_SIZE - 1)
        {
            printf("Game Over!");
            break;
        }

        sleep(1);
    }

    return 0;
}