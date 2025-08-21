//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

#define FOOD_NUM 10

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
Food food[FOOD_NUM];

void initialize()
{
    pacman.x = MAP_SIZE / 2;
    pacman.y = MAP_SIZE - 1;
    pacman.direction = 0;

    for (int i = 0; i < FOOD_NUM; i++)
    {
        food[i].x = rand() % MAP_SIZE;
        food[i].y = rand() % MAP_SIZE;
    }
}

void draw_map()
{
    for (int y = 0; y < MAP_SIZE; y++)
    {
        for (int x = 0; x < MAP_SIZE; x++)
        {
            if (x == pacman.x && y == pacman.y)
            {
                printf("O ");
            }
            else if (food[0].x == x && food[0].y == y)
            {
                printf("F ");
            }
            else
            {
                printf(". ");
            }
        }

        printf("\n");
    }
}

void update_pacman()
{
    switch (pacman.direction)
    {
        case 0:
            pacman.x--;
            break;
        case 1:
            pacman.x++;
            break;
        case 2:
            pacman.y--;
            break;
        case 3:
            pacman.y++;
            break;
    }

    if (pacman.x < 0 || pacman.x >= MAP_SIZE)
    {
        pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.y < 0 || pacman.y >= MAP_SIZE)
    {
        pacman.direction = (pacman.direction + 1) % 4;
    }
}

int main()
{
    initialize();

    while (1)
    {
        draw_map();
        update_pacman();

        if (food[0].x == pacman.x && food[0].y == pacman.y)
        {
            printf("You win!");
            break;
        }

        sleep(0.1);
    }

    return 0;
}