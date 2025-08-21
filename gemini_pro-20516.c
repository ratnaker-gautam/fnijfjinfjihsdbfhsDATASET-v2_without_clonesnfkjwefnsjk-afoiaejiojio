//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: Cryptic
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define MAP_WIDTH 25
#define MAP_HEIGHT 25
#define PLAYER_X 12
#define PLAYER_Y 12

char map[MAP_WIDTH][MAP_HEIGHT];
int playerX = PLAYER_X;
int playerY = PLAYER_Y;
int score = 0;

void generateMap()
{
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            map[y][x] = x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1 ? '#' : ' ';
        }
    }

    for (int i = 0; i < 10; i++)
    {
        int x = rand() % (MAP_WIDTH - 2) + 1;
        int y = rand() % (MAP_HEIGHT - 2) + 1;
        while (map[y][x] != ' ')
        {
            x = rand() % (MAP_WIDTH - 2) + 1;
            y = rand() % (MAP_HEIGHT - 2) + 1;
        }
        map[y][x] = '*';
    }
}

void drawMap()
{
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            printf("%c", map[y][x]);
        }
        printf("\n");
    }
}

void updatePlayer(int dx, int dy)
{
    if (map[playerY + dy][playerX + dx] != '#')
    {
        if (map[playerY + dy][playerX + dx] == '*')
        {
            score++;
        }
        playerX += dx;
        playerY += dy;
    }
}

int main()
{
    srand(time(NULL));
    generateMap();
    while (true)
    {
        drawMap();
        printf("Score: %d\n", score);
        char input = getchar();
        switch (input)
        {
        case 'w':
            updatePlayer(0, -1);
            break;
        case 's':
            updatePlayer(0, 1);
            break;
        case 'a':
            updatePlayer(-1, 0);
            break;
        case 'd':
            updatePlayer(1, 0);
            break;
        case 'q':
            return 0;
        }
    }
    return 0;
}