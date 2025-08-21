//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: relaxed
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

void initializePacman()
{
    pacman.x = 0;
    pacman.y = 0;
    pacman.direction = 1;
}

void movePacman()
{
    switch (pacman.direction)
    {
        case 1:
            pacman.x++;
            break;
        case 2:
            pacman.y++;
            break;
        case 3:
            pacman.x--;
            break;
        case 4:
            pacman.y--;
            break;
    }
}

void drawBoard()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (i == pacman.x && j == pacman.y)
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

int main()
{
    initializePacman();

    while (1)
    {
        movePacman();
        drawBoard();

        if (pacman.x >= BOARD_SIZE - PACMAN_SIZE || pacman.x <= 0)
        {
            pacman.direction = 3 - pacman.direction;
        }

        if (pacman.y >= BOARD_SIZE - PACMAN_SIZE || pacman.y <= 0)
        {
            pacman.direction = 4 - pacman.direction;
        }

        sleep(0.1);
    }

    return 0;
}