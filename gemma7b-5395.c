//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_SIZE 5
#define PACMAN_SPEED 3

#define FOOD_SIZE 3

typedef struct Pacman
{
    int x;
    int y;
    int dir;
    int speed;
} Pacman;

typedef struct Food
{
    int x;
    int y;
} Food;

Pacman pacman;
Food food;

void draw_map()
{
    int i, j;
    for (i = 0; i < MAP_HEIGHT; i++)
    {
        for (j = 0; j < MAP_WIDTH; j++)
        {
            if (pacman.x == j && pacman.y == i)
            {
                printf("O ");
            }
            else if (food.x == j && food.y == i)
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

void move_pacman()
{
    switch (pacman.dir)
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

    if (pacman.x >= MAP_WIDTH - PACMAN_SIZE || pacman.x < 0)
    {
        pacman.dir = (pacman.dir + 1) % 4;
    }

    if (pacman.y >= MAP_HEIGHT - PACMAN_SIZE || pacman.y < 0)
    {
        pacman.dir = (pacman.dir + 1) % 4;
    }
}

void place_food()
{
    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;
}

int main()
{
    int game_over = 0;

    pacman.x = 0;
    pacman.y = 0;
    pacman.dir = 0;
    pacman.speed = PACMAN_SPEED;

    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;

    while (!game_over)
    {
        draw_map();
        move_pacman();
        place_food();

        if (pacman.x == food.x && pacman.y == food.y)
        {
            printf("Pac-Man eats the food!\n");
            place_food();
        }
        else if (pacman.x >= MAP_WIDTH - PACMAN_SIZE || pacman.x < 0)
        {
            printf("Game Over!\n");
            game_over = 1;
        }
        else if (pacman.y >= MAP_HEIGHT - PACMAN_SIZE || pacman.y < 0)
        {
            printf("Game Over!\n");
            game_over = 1;
        }
    }

    return 0;
}