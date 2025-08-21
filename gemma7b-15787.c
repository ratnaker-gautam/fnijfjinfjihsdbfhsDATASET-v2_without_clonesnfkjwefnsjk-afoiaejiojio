//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

#define PLAYER_SHIP_SIZE 3
#define BULLET_SIZE 2

typedef struct Ship
{
    int x;
    int y;
    int direction;
    int bullets[BULLET_SIZE];
} Ship;

Ship playerShip;
Ship invaderShips[WIDTH * HEIGHT];

void initializeShips()
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        invaderShips[i].x = -1;
        invaderShips[i].y = -1;
    }

    playerShip.x = WIDTH / 2;
    playerShip.y = HEIGHT - 1;
    playerShip.direction = 0;
    playerShip.bullets[0] = playerShip.bullets[1] = playerShip.bullets[2] = -1;
}

void drawShips()
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
    {
        if (invaderShips[i].x != -1)
        {
            printf("o ");
        }
        else
        {
            printf("  ");
        }
    }

    printf("\n");

    printf("S ");
    for (int i = 0; i < PLAYER_SHIP_SIZE; i++)
    {
        printf("%c ", playerShip.bullets[i] == -1 ? '.' : '*');
    }

    printf("\n");
}

void moveShips()
{
    time_t t = time(NULL);

    if (t % 2 == 0)
    {
        for (int i = 0; i < WIDTH * HEIGHT; i++)
        {
            if (invaderShips[i].x != -1)
            {
                switch (invaderShips[i].direction)
                {
                    case 0:
                        invaderShips[i].x--;
                        break;
                    case 1:
                        invaderShips[i].x++;
                        break;
                    case 2:
                        invaderShips[i].y--;
                        break;
                    case 3:
                        invaderShips[i].y++;
                        break;
                }
            }
        }
    }
}

int main()
{
    initializeShips();

    while (1)
    {
        drawShips();
        moveShips();
        sleep(1);
    }

    return 0;
}