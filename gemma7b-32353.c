//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: active
#include <stdlib.h>
#include <stdio.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 25

#define PACMAN_SIZE 10

typedef struct Pacman
{
    int x;
    int y;
    int direction;
} Pacman;

Pacman pacman;

void initializePacman()
{
    pacman.x = SCREEN_WIDTH / 2;
    pacman.y = SCREEN_HEIGHT - 1;
    pacman.direction = 0;
}

void drawPacman()
{
    printf(" ");
    for (int i = 0; i < pacman.x; i++)
    {
        printf(" ");
    }
    printf("O");
    for (int i = pacman.x + PACMAN_SIZE; i < SCREEN_WIDTH; i++)
    {
        printf(" ");
    }
    printf("\n");
}

void movePacman()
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

int main()
{
    initializePacman();

    while (1)
    {
        drawPacman();
        movePacman();

        if (pacman.x >= SCREEN_WIDTH - PACMAN_SIZE || pacman.x <= 0)
        {
            pacman.direction = (pacman.direction + 1) % 4;
        }
        if (pacman.y <= 0)
        {
            pacman.direction = (pacman.direction + 1) % 4;
        }

        sleep(1);
    }

    return 0;
}