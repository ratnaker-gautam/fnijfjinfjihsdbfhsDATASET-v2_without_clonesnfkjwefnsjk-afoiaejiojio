//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct Pacman
{
    int x;
    int y;
    int direction;
} Pacman;

Pacman pac_man;

void draw_map()
{
    for (int y = 0; y < MAP_SIZE; y++)
    {
        for (int x = 0; x < MAP_SIZE; x++)
        {
            if (x == pac_man.x && y == pac_man.y)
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

void move_pacman()
{
    switch (pac_man.direction)
    {
        case 0:
            pac_man.x++;
            break;
        case 1:
            pac_man.y++;
            break;
        case 2:
            pac_man.x--;
            break;
        case 3:
            pac_man.y--;
            break;
    }
}

void handle_input()
{
    int input = getchar();

    switch (input)
    {
        case 'w':
            pac_man.direction = 1;
            break;
        case 'a':
            pac_man.direction = 2;
            break;
        case 's':
            pac_man.direction = 0;
            break;
        case 'd':
            pac_man.direction = 3;
            break;
    }
}

int main()
{
    pac_man.x = MAP_SIZE / 2;
    pac_man.y = MAP_SIZE / 2;
    pac_man.direction = 0;

    draw_map();

    while (1)
    {
        move_pacman();
        draw_map();
        handle_input();
    }

    return 0;
}