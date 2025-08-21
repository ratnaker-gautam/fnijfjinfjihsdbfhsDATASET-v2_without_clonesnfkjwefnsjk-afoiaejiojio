//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct PacmanPacman
{
    int x;
    int y;
    int direction;
} PacmanPacman;

PacmanPacman pacman;

void initializePacman()
{
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE / 2;
    pacman.direction = 0;
}

void movePacman()
{
    switch (pacman.direction)
    {
        case 0:
            pacman.x++;
            break;
        case 1:
            pacman.y++;
            break;
        case 2:
            pacman.x--;
            break;
        case 3:
            pacman.y--;
            break;
    }
}

void drawPacman()
{
    for (int y = 0; y < MAP_SIZE; y++)
    {
        for (int x = 0; x < MAP_SIZE; x++)
        {
            if (x == pacman.x && y == pacman.y)
            {
                printf("O ");
            }
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main()
{
    initializePacman();

    while (1)
    {
        movePacman();
        drawPacman();

        if (pacman.x == MAP_SIZE - 1 || pacman.x == 0)
        {
            pacman.direction = (pacman.direction + 1) % 4;
        }
        if (pacman.y == MAP_SIZE - 1 || pacman.y == 0)
        {
            pacman.direction = (pacman.direction + 1) % 4;
        }

        sleep(1);
    }

    return 0;
}