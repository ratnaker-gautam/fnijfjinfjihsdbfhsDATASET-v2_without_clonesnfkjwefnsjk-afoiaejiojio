//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 5
#define BALL_SIZE 2
#define PADDLE_SIZE 1

int main()
{
    int map[MAP_SIZE][MAP_SIZE] = {{0, 1, 1, 0, 0},
                                {1, 1, 1, 1, 0},
                                {0, 1, 1, 1, 0},
                                {0, 0, 1, 1, 0},
                                {0, 0, 0, 0, 0}};

    int ball_x = 2;
    int ball_y = 2;
    int paddle_x = 1;
    int paddle_y = MAP_SIZE - 1;

    char direction = 'r';

    while (1)
    {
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

        if (map[ball_y][ball_x] == 1)
        {
            direction = 'r';
            ball_x--;
        }

        if (ball_x == paddle_x && ball_y == paddle_y)
        {
            direction = 'u';
            ball_y--;
        }

        system("clear");
        for (int y = 0; y < MAP_SIZE; y++)
        {
            for (int x = 0; x < MAP_SIZE; x++)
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
                    printf(". ");
                }
            }
            printf("\n");
        }

        if (ball_x == MAP_SIZE - 1 || ball_x == 0)
        {
            direction = 'u';
            ball_y--;
        }

        if (ball_y == 0)
        {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}