//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman
{
    int x, y;
    int direction;
} Pacman;

Pacman pacman;

void initializePacman()
{
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE - 1;
    pacman.direction = 0;
}

void drawMap()
{
    for (int y = 0; y < MAP_SIZE; y++)
    {
        for (int x = 0; x < MAP_SIZE; x++)
        {
            if (x == pacman.x && y == pacman.y)
            {
                printf("O");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }
}

void movePacman()
{
    switch (pacman.direction)
    {
        case 0:
            pacman.x++;
            break;
        case 1:
            pacman.y--;
            break;
        case 2:
            pacman.x--;
            break;
        case 3:
            pacman.y++;
            break;
    }

    if (pacman.x >= MAP_SIZE - PACMAN_SIZE || pacman.x < 0)
    {
        pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.y >= MAP_SIZE - PACMAN_SIZE || pacman.y < 0)
    {
        pacman.direction = (pacman.direction + 1) % 4;
    }
}

int main()
{
    initializePacman();

    while (1)
    {
        drawMap();
        movePacman();
        sleep(1);
    }

    return 0;
}