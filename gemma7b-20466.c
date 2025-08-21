//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

#define UP_BOUND 0
#define DOWN_BOUND 20

#define BULLET_SPEED 5
#define SHIP_SPEED 2

#define SHIP_WIDTH 5
#define SHIP_HEIGHT 3

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 2

int main()
{
    // Initialize variables
    int ship_x = RIGHT_BOUND / 2;
    int ship_y = DOWN_BOUND - 1;
    int bullet_x = LEFT_BOUND;
    int bullet_y = UP_BOUND;
    int direction = 1;
    int bullets_left = 5;

    // Game loop
    while (!bullets_left)
    {
        // Display the game area
        system("clear");
        for (int y = UP_BOUND; y <= DOWN_BOUND; y++)
        {
            for (int x = LEFT_BOUND; x <= RIGHT_BOUND; x++)
            {
                if (x == bullet_x && y == bullet_y)
                {
                    printf("O");
                }
                else if (x == ship_x && y == ship_y)
                {
                    printf("S");
                }
                else
                {
                    printf(".");
                }
            }
            printf("\n");
        }

        // Move the ship
        ship_x += direction * SHIP_SPEED;

        // Check if the ship has reached the bounds
        if (ship_x < LEFT_BOUND || ship_x > RIGHT_BOUND)
        {
            direction *= -1;
        }

        // Move the bullet
        bullet_x += direction * BULLET_SPEED;

        // Check if the bullet has reached the bounds
        if (bullet_x < LEFT_BOUND || bullet_x > RIGHT_BOUND)
        {
            bullets_left--;
        }

        // Check if the bullet has hit the ship
        if (bullet_x == ship_x && bullet_y == ship_y)
        {
            bullets_left--;
        }

        // Sleep for a while
        sleep(1);
    }

    // Game over
    system("clear");
    printf("Game over!");

    return 0;
}