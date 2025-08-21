//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

struct Pacman
{
    int x;
    int y;
    int direction;
    int speed;
};

void draw_map(struct Pacman pacman)
{
    system("clear");
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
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

void move_pacman(struct Pacman *pacman)
{
    switch (pacman->direction)
    {
        case 0:
            pacman->x++;
            break;
        case 1:
            pacman->y++;
            break;
        case 2:
            pacman->x--;
            break;
        case 3:
            pacman->y--;
            break;
    }
}

int main()
{
    struct Pacman pacman;
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;
    pacman.direction = 0;
    pacman.speed = 1;

    draw_map(pacman);

    while (1)
    {
        move_pacman(&pacman);
        draw_map(pacman);

        if (pacman.x >= WIDTH - 1 || pacman.x <= 0)
        {
            pacman.direction = (pacman.direction + 1) % 4;
        }
        if (pacman.y >= HEIGHT - 1 || pacman.y <= 0)
        {
            pacman.direction = (pacman.direction + 1) % 4;
        }

        if (rand() % 100 == 0)
        {
            pacman.speed++;
        }

        sleep(0.1);
    }

    return 0;
}