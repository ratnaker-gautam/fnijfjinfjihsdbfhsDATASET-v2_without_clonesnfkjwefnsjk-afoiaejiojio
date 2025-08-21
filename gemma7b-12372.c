//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5

#define UP_BOUND 0
#define DOWN_BOUND 3

#define BULLET_SPEED 1
#define SHIP_SPEED 0.5

#define BULLET_WIDTH 2
#define SHIP_WIDTH 3

int main()
{
    // Initialize variables
    int shipX = RIGHT_BOUND / 2;
    int shipY = DOWN_BOUND;
    int bulletX = LEFT_BOUND;
    int bulletY = UP_BOUND;
    int direction = 1;
    int bulletsLeft = 5;

    // Game loop
    while (! bulletsLeft)
    {
        // Update bullet
        bulletX += direction * BULLET_SPEED;

        // Check if bullet has reached bounds
        if (bulletX < LEFT_BOUND || bulletX > RIGHT_BOUND)
        {
            direction *= -1;
        }

        // Update ship
        shipX += direction * SHIP_SPEED;

        // Check if ship has reached bounds
        if (shipX < LEFT_BOUND || shipX > RIGHT_BOUND)
        {
            shipX = RIGHT_BOUND / 2;
        }

        // Draw the game
        system("clear");
        for (int y = UP_BOUND; y <= DOWN_BOUND; y++)
        {
            for (int x = LEFT_BOUND; x <= RIGHT_BOUND; x++)
            {
                // Draw bullet
                if (bulletX == x && bulletY == y)
                {
                    printf("O ");
                }
                // Draw ship
                else if (shipX == x && shipY == y)
                {
                    printf("S ");
                }
                else
                {
                    printf(". ");
                }
            }
            printf("\n");
        }

        // Check if the ship has been destroyed
        if (bulletY == shipY)
        {
            bulletsLeft = 0;
        }

        // Pause the game
        sleep(1);
    }

    // Game over
    system("clear");
    printf("Game Over!");

    return 0;
}