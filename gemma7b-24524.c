//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 10

#define PLAYER_X 0
#define PLAYER_Y 0

#define BALL_X 5
#define BALL_Y 5

#define BALL_SPEED_X 1
#define BALL_SPEED_Y 1

int map[MAP_WIDTH][MAP_HEIGHT] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 1, 1, 1, 0, 0, 0},
{0, 0, 0, 0, 1, 1, 1, 0, 0, 0},
{0, 0, 0, 0, 1, 1, 1, 0, 0, 0},
{0, 0, 0, 0, 1, 1, 1, 0, 0, 0},
{0, 0, 0, 0, 1, 1, 1, 0, 0, 0},
{0, 0, 0, 0, 1, 1, 1, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

void draw_map()
{
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (map[x][y] == 1)
            {
                printf("%c ", '#');
            }
            else
            {
                printf("%c ", ' ');
            }
        }

        printf("\n");
    }
}

int main()
{
    draw_map();

    return 0;
}