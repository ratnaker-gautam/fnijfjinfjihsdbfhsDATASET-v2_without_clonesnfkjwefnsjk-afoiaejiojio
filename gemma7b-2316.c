//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: irregular
#include <stdlib.h>
#include <stdio.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

int main()
{
    int x = 0, y = 0, direction = RIGHT, speed = 1, map[5][5] = {{1, 1, 1, 0, 1},
    {1, 0, 1, 1, 0},
    {1, 1, 1, 1, 1},
    {1, 0, 1, 0, 0},
    {1, 1, 1, 0, 1}};

    system("clear");
    draw_map(map, x, y);

    while (!map[y][x] && direction != DOWN)
    {
        sleep(0.1);
        switch (direction)
        {
            case LEFT:
                x--;
                break;
            case RIGHT:
                x++;
                break;
            case UP:
                y--;
                break;
            case DOWN:
                y++;
                break;
        }

        system("clear");
        draw_map(map, x, y);
    }

    printf("Congratulations! You won!");
    return 0;
}

void draw_map(int **map, int x, int y)
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (map[i][j] == 1)
            {
                printf("%c ", ' ');
            }
            else if (x == j && y == i)
            {
                printf("%c ", '*');
            }
            else
            {
                printf("%c ", '.');
            }
        }
        printf("\n");
    }
}