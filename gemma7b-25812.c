//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 10
#define PLAYER_SIZE 2

int map[MAP_SIZE][MAP_SIZE] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
{0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

int player_x = 0;
int player_y = 0;

void draw_map()
{
    for (int y = 0; y < MAP_SIZE; y++)
    {
        for (int x = 0; x < MAP_SIZE; x++)
        {
            printf("%c ", map[x][y] ? '#' : '.');
        }
        printf("\n");
    }
}

void move_player(int dx, int dy)
{
    if (map[player_x + dx][player_y + dy] == 0)
    {
        player_x += dx;
        player_y += dy;
    }
}

int main()
{
    map[player_x][player_y] = 1;
    draw_map();

    move_player(1, 0);
    move_player(0, 1);
    move_player(-1, 0);
    move_player(0, -1);

    draw_map();

    return 0;
}