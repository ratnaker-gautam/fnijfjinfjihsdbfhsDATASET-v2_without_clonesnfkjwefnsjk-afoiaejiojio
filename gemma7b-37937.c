//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1024

typedef struct Ship
{
    int x;
    int y;
    int size;
} Ship;

Ship ships[MAX_SIZE];

void initializeShips()
{
    for(int i = 0; i < MAX_SIZE; i++)
    {
        ships[i].x = -1;
        ships[i].y = -1;
        ships[i].size = 0;
    }
}

void placeShip(int x, int y, int size)
{
    for(int i = 0; i < MAX_SIZE; i++)
    {
        if(ships[i].x == x && ships[i].y == y && ships[i].size == size)
        {
            return;
        }
    }

    ships[MAX_SIZE - 1].x = x;
    ships[MAX_SIZE - 1].y = y;
    ships[MAX_SIZE - 1].size = size;
}

int checkCollision(int x, int y)
{
    for(int i = 0; i < MAX_SIZE; i++)
    {
        if(ships[i].x == x && ships[i].y == y)
        {
            return 1;
        }
    }

    return 0;
}

int main()
{
    initializeShips();

    placeShip(2, 3, 5);
    placeShip(4, 5, 3);
    placeShip(6, 7, 2);

    if(checkCollision(3, 4) == 1)
    {
        printf("Collision!");
    }
    else
    {
        printf("No collision.");
    }

    return 0;
}