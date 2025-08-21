//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

typedef struct Ship
{
    int x;
    int y;
    int direction;
} Ship;

Ship ships[5];

void initializeShips()
{
    for (int i = 0; i < 5; i++)
    {
        ships[i].x = rand() % MAX_WIDTH;
        ships[i].y = rand() % MAX_HEIGHT;
        ships[i].direction = rand() % 2;
    }
}

void drawShips()
{
    for (int i = 0; i < 5; i++)
    {
        printf("O ");
        switch (ships[i].direction)
        {
            case 0:
                printf("|\n");
                break;
            case 1:
                printf("||\n");
                break;
        }
        printf("  ");
    }
}

int main()
{
    initializeShips();
    drawShips();

    return 0;
}