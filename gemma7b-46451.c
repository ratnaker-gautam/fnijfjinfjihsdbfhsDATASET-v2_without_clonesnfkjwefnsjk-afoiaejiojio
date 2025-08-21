//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50
#define TOP_BOUND 0
#define BOTTOM_BOUND 20

#define BULLET_SPEED 5
#define SHIP_SPEED 3

int main()
{
    int x = RIGHT_BOUND / 2;
    int y = TOP_BOUND;
    int bulletX = LEFT_BOUND;
    int bulletY = BOTTOM_BOUND;

    char direction = ' ';

    // Initialize random number generator
    srand(time(NULL));

    // Game loop
    while (1)
    {
        // Draw the ship
        printf("O ");
        for (int i = 0; i < x; i++)
        {
            printf("=");
        }
        printf("\n");

        // Draw the bullet
        printf("X ");
        for (int i = 0; i < bulletX; i++)
        {
            printf("=");
        }
        printf("\n");

        // Move the bullet
        bulletX += BULLET_SPEED * direction;

        // Check if the bullet has reached the edge of the screen
        if (bulletX < LEFT_BOUND || bulletX > RIGHT_BOUND)
        {
            direction *= -1;
        }

        // Move the ship
        x += SHIP_SPEED * direction;

        // Check if the ship has reached the edge of the screen
        if (x < LEFT_BOUND || x > RIGHT_BOUND)
        {
            printf("Game Over!");
            exit(0);
        }

        // Pause the game
        sleep(1);
    }
}