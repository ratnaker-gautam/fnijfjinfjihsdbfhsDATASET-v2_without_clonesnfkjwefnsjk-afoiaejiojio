//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 10
#define MAX_HEIGHT 20

int main()
{
    int x = 0, y = 0, direction = 1, speed = 1, wall_x = MAX_WIDTH / 2, wall_y = MAX_HEIGHT - 1;

    char board[MAX_WIDTH][MAX_HEIGHT] = { '.' };

    board[wall_x][wall_y] = '#';

    while (1)
    {
        system("clear");

        for (int i = 0; i < MAX_WIDTH; i++)
        {
            for (int j = 0; j < MAX_HEIGHT; j++)
            {
                printf("%c ", board[i][j]);
            }

            printf("\n");
        }

        switch (direction)
        {
            case 1:
                y++;
                break;
            case 2:
                x++;
                break;
            case 3:
                y--;
                break;
            case 4:
                x--;
                break;
        }

        if (board[x][y] == '#')
        {
            direction = 3;
            speed = -1;
        }

        if (x == wall_x && y == wall_y)
        {
            direction = 3;
            speed = -1;
        }

        board[x][y] = 'o';

        sleep(speed);
    }

    return 0;
}