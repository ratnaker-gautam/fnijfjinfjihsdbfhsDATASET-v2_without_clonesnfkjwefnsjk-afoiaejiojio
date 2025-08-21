//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman
{
    int x, y;
    int direction;
} Pacman;

Pacman pacman;

void initialize_pacman(void)
{
    pacman.x = BOARD_SIZE / 2;
    pacman.y = BOARD_SIZE - 1;
    pacman.direction = 0;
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
}

void draw_pacman(void)
{
    for (int y = pacman.y - PACMAN_SIZE / 2; y <= pacman.y + PACMAN_SIZE / 2; y++)
    {
        for (int x = pacman.x - PACMAN_SIZE / 2; x <= pacman.x + PACMAN_SIZE / 2; x++)
        {
            if (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE)
            {
                printf("o");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main(void)
{
    initialize_pacman();

    for (int i = 0; i < 100; i++)
    {
        move_pacman();
        draw_pacman();
        sleep(0.1);
    }

    return 0;
}