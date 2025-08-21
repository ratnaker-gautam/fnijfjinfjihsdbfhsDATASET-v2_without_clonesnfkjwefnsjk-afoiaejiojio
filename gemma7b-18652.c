//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, BALL_SIZE, 0},
    {0, 0, 0, BALL_SIZE, 0},
    {0, 0, 0, 0, 0}};

    int ball_x = 2;
    int ball_y = 2;

    int direction = 1;

    while (1)
    {
        switch (direction)
        {
            case 1:
                ball_x++;
                break;
            case 2:
                ball_y++;
                break;
            case 3:
                ball_x--;
                break;
            case 4:
                ball_y--;
                break;
        }

        if (board[ball_x][ball_y] == BALL_SIZE)
        {
            board[ball_x][ball_y] = 0;
            direction *= -1;
        }

        if (board[ball_x][ball_y] == 0)
        {
            printf("Game Over!\n");
            break;
        }

        system("clear");

        for (int y = 0; y < BOARD_SIZE; y++)
        {
            for (int x = 0; x < BOARD_SIZE; x++)
            {
                printf("%d ", board[x][y]);
            }

            printf("\n");
        }

        sleep(1);
    }

    return 0;
}