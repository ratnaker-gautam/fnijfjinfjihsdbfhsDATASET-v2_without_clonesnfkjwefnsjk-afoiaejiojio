//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20

typedef struct Pacman
{
    int x;
    int y;
    int direction;
    int speed;
} Pacman;

Pacman pacman;

void draw_board()
{
    system("cls");
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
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

void move_pacman()
{
    switch (pacman.direction)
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

    if (pacman.x >= BOARD_SIZE - 1)
    {
        pacman.direction = 2;
    }
    if (pacman.x <= 0)
    {
        pacman.direction = 0;
    }
    if (pacman.y >= BOARD_SIZE - 1)
    {
        pacman.direction = 3;
    }
    if (pacman.y <= 0)
    {
        pacman.direction = 1;
    }
}

int main()
{
    pacman.x = 5;
    pacman.y = 5;
    pacman.direction = 0;
    pacman.speed = 1;

    draw_board();

    while (1)
    {
        move_pacman();
        draw_board();

        sleep(pacman.speed);
    }

    return 0;
}