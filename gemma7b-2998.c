//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5
#define FOOD_SIZE 5

typedef struct Pacman
{
    int x;
    int y;
    int direction;
} Pacman;

typedef struct Food
{
    int x;
    int y;
} Food;

Pacman pacman;
Food food;

void initialize()
{
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE - 1;
    pacman.direction = 0;

    food.x = rand() % MAP_SIZE;
    food.y = rand() % MAP_SIZE;
}

void movePacman()
{
    switch (pacman.direction)
    {
        case 0:
            pacman.y--;
            break;
        case 1:
            pacman.x++;
            break;
        case 2:
            pacman.y++;
            break;
        case 3:
            pacman.x--;
            break;
    }

    if (pacman.x < 0)
    {
        pacman.direction = 1;
    }
    else if (pacman.x >= MAP_SIZE - 1)
    {
        pacman.direction = 3;
    }
    if (pacman.y < 0)
    {
        pacman.direction = 0;
    }
    else if (pacman.y >= MAP_SIZE - 1)
    {
        pacman.direction = 2;
    }
}

void drawMap()
{
    for (int y = 0; y < MAP_SIZE; y++)
    {
        for (int x = 0; x < MAP_SIZE; x++)
        {
            if (x == pacman.x && y == pacman.y)
            {
                printf("P");
            }
            else if (x == food.x && y == food.y)
            {
                printf("F");
            }
            else
            {
                printf(".");
            }
        }

        printf("\n");
    }
}

int main()
{
    initialize();

    for (int i = 0; i < 100; i++)
    {
        movePacman();
        drawMap();
    }

    return 0;
}