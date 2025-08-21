//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_SIZE 5
#define FOOD_SIZE 2

typedef struct PacmanPacman
{
    int x;
    int y;
    int direction;
    int speed;
} PacmanPacman;

typedef struct FoodFood
{
    int x;
    int y;
} FoodFood;

PacmanPacman pacman;
FoodFood food;

void initialize()
{
    pacman.x = 10;
    pacman.y = 10;
    pacman.direction = 1;
    pacman.speed = 1;

    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;
}

void movePacman()
{
    switch (pacman.direction)
    {
        case 1:
            pacman.x++;
            break;
        case 2:
            pacman.y++;
            break;
        case 3:
            pacman.x--;
            break;
        case 4:
            pacman.y--;
            break;
    }

    if (pacman.x >= MAP_WIDTH - PACMAN_SIZE)
    {
        pacman.direction = 3;
    }

    if (pacman.x <= 0)
    {
        pacman.direction = 1;
    }

    if (pacman.y >= MAP_HEIGHT - PACMAN_SIZE)
    {
        pacman.direction = 2;
    }

    if (pacman.y <= 0)
    {
        pacman.direction = 4;
    }
}

void drawMap()
{
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (x == pacman.x && y == pacman.y)
            {
                printf("O");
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

    while (1)
    {
        movePacman();
        drawMap();

        if (pacman.x == food.x && pacman.y == food.y)
        {
            initialize();
        }

        sleep(0.1);
    }

    return 0;
}