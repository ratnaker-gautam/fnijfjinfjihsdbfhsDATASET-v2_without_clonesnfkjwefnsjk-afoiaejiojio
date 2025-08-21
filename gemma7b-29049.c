//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PAC_MAN_SIZE 5

#define FOOD_SIZE 5

#define BORDER_SIZE 2

typedef struct Pacman
{
    int x, y;
    int direction;
} Pacman;

typedef struct Food
{
    int x, y;
} Food;

Pacman pacman;
Food food;

void drawMap()
{
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            if (x == pacman.x && y == pacman.y)
            {
                printf("P");
            }
            else if (x == food.x && y == food.y)
            {
                printf("F");
            }
            else if (x % BORDER_SIZE == 0 || y % BORDER_SIZE == 0)
            {
                printf("#");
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
            pacman.y++;
            break;
        case 2:
            pacman.x--;
            break;
        case 3:
            pacman.y--;
            break;
    }

    if (pacman.x >= MAP_WIDTH - PAC_MAN_SIZE || pacman.x <= 0)
    {
        pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.y >= MAP_HEIGHT - PAC_MAN_SIZE || pacman.y <= 0)
    {
        pacman.direction = (pacman.direction + 1) % 4;
    }
}

void placeFood()
{
    food.x = rand() % (MAP_WIDTH - FOOD_SIZE);
    food.y = rand() % (MAP_HEIGHT - FOOD_SIZE);
}

int main()
{
    srand(time(NULL));

    pacman.x = 5;
    pacman.y = 5;
    pacman.direction = 0;

    food.x = rand() % (MAP_WIDTH - FOOD_SIZE);
    food.y = rand() % (MAP_HEIGHT - FOOD_SIZE);

    drawMap();

    while (1)
    {
        movePacman();
        drawMap();

        if (pacman.x == food.x && pacman.y == food.y)
        {
            placeFood();
        }
    }

    return 0;
}