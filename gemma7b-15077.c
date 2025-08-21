//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 20

typedef struct Pacman
{
    int x, y;
    int direction;
} Pacman;

Pacman pacman;

void draw_map(void)
{
    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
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

void move_pacman(void)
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

    if (pacman.x < 0 || pacman.x >= MAP_WIDTH)
    {
        pacman.direction = (pacman.direction + 1) % 4;
    }
    if (pacman.y < 0 || pacman.y >= MAP_HEIGHT)
    {
        pacman.direction = (pacman.direction + 1) % 4;
    }
}

int main()
{
    pacman.x = 0;
    pacman.y = 0;
    pacman.direction = 0;

    srand(time(NULL));

    while (1)
    {
        draw_map();
        move_pacman();
        sleep(0.1);
    }

    return 0;
}