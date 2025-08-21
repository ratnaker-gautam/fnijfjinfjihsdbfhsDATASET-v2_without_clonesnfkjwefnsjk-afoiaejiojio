//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 20
#define SHIP_SIZE 5

typedef struct Ship
{
    int x;
    int y;
    int direction;
    int lives;
} Ship;

Ship ships[SHIP_SIZE];

void initializeShips()
{
    for (int i = 0; i < SHIP_SIZE; i++)
    {
        ships[i].x = rand() % GRID_SIZE;
        ships[i].y = rand() % GRID_SIZE;
        ships[i].direction = rand() % 2;
        ships[i].lives = 3;
    }
}

void drawGrid()
{
    for (int y = 0; y < GRID_SIZE; y++)
    {
        for (int x = 0; x < GRID_SIZE; x++)
        {
            int isShipThere = 0;
            for (int i = 0; i < SHIP_SIZE; i++)
            {
                if (ships[i].x == x && ships[i].y == y)
                {
                    isShipThere = 1;
                }
            }

            if (isShipThere)
            {
                printf("%c", 'S');
            }
            else
            {
                printf("%c", '.');
            }
        }

        printf("\n");
    }
}

void moveShips()
{
    for (int i = 0; i < SHIP_SIZE; i++)
    {
        switch (ships[i].direction)
        {
            case 0:
                ships[i].x++;
                break;
            case 1:
                ships[i].x--;
                break;
            case 2:
                ships[i].y++;
                break;
            case 3:
                ships[i].y--;
                break;
        }

        if (ships[i].x < 0 || ships[i].x >= GRID_SIZE)
        {
            ships[i].direction = (ships[i].direction + 1) % 2;
        }

        if (ships[i].y < 0 || ships[i].y >= GRID_SIZE)
        {
            ships[i].direction = (ships[i].direction + 1) % 2;
        }
    }
}

void checkCollisions()
{
    for (int i = 0; i < SHIP_SIZE; i++)
    {
        for (int j = 0; j < SHIP_SIZE; j++)
        {
            if (i != j && ships[i].x == ships[j].x && ships[i].y == ships[j].y)
            {
                ships[i].lives--;
            }
        }
    }
}

int main()
{
    initializeShips();
    drawGrid();
    moveShips();
    checkCollisions();

    return 0;
}