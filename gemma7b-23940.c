//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NORTH 0
#define SOUTH 1
#define EAST 2
#define WEST 3

#define MAP_SIZE 10

typedef struct Point {
    int x;
    int y;
} Point;

Point currentPosition;
Point destinationPosition;
int direction;

void initializeMap()
{
    currentPosition.x = MAP_SIZE / 2;
    currentPosition.y = MAP_SIZE / 2;
    destinationPosition.x = 0;
    destinationPosition.y = 0;
    direction = NORTH;
}

void moveCharacter()
{
    switch (direction)
    {
        case NORTH:
            currentPosition.y--;
            break;
        case SOUTH:
            currentPosition.y++;
            break;
        case EAST:
            currentPosition.x++;
            break;
        case WEST:
            currentPosition.x--;
            break;
    }

    if (currentPosition.x == destinationPosition.x && currentPosition.y == destinationPosition.y)
    {
        destinationPosition.x = MAP_SIZE / 2;
        destinationPosition.y = MAP_SIZE / 2;
        direction = NORTH;
    }
}

void drawMap()
{
    for (int x = 0; x < MAP_SIZE; x++)
    {
        for (int y = 0; y < MAP_SIZE; y++)
        {
            if (x == currentPosition.x && y == currentPosition.y)
            {
                printf("X ");
            }
            else if (x == destinationPosition.x && y == destinationPosition.y)
            {
                printf("D ");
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
    initializeMap();

    for (int i = 0; i < 10; i++)
    {
        moveCharacter();
        drawMap();
    }

    return 0;
}