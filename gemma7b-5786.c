//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman
{
    int x, y;
    int dx, dy;
    int speed;
} Pacman;

Pacman pacman;

void draw_map(void)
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

void move_pacman(void)
{
    pacman.x += pacman.dx * pacman.speed;
    pacman.y += pacman.dy * pacman.speed;

    if (pacman.x >= MAP_SIZE - PACMAN_SIZE || pacman.x <= 0)
    {
        pacman.dx *= -1;
    }

    if (pacman.y >= MAP_SIZE - PACMAN_SIZE || pacman.y <= 0)
    {
        pacman.dy *= -1;
    }
}

int main(void)
{
    pacman.x = 5;
    pacman.y = 5;
    pacman.dx = 1;
    pacman.dy = 1;
    pacman.speed = 1;

    while (1)
    {
        draw_map();
        move_pacman();
        sleep(1);
    }

    return 0;
}