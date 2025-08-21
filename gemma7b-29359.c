//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5
#define FOOD_SIZE 5

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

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
    pacman.y = MAP_SIZE / 2;
    pacman.direction = RIGHT;

    food.x = rand() % MAP_SIZE;
    food.y = rand() % MAP_SIZE;
}

void draw_map()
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

void move_pacman()
{
    switch (pacman.direction)
    {
        case LEFT:
            pacman.x--;
            break;
        case RIGHT:
            pacman.x++;
            break;
        case UP:
            pacman.y--;
            break;
        case DOWN:
            pacman.y++;
            break;
    }
}

void eat_food()
{
    if (pacman.x == food.x && pacman.y == food.y)
    {
        food.x = rand() % MAP_SIZE;
        food.y = rand() % MAP_SIZE;
    }
}

int main()
{
    initialize();

    while (1)
    {
        draw_map();
        move_pacman();
        eat_food();

        if (pacman.x == MAP_SIZE - 1 || pacman.x == 0)
        {
            pacman.direction *= -1;
        }
        if (pacman.y == MAP_SIZE - 1 || pacman.y == 0)
        {
            pacman.direction *= -1;
        }

        sleep(1);
    }

    return 0;
}