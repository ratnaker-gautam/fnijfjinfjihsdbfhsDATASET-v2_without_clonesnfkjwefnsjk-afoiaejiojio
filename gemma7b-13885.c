//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5

#define BULLET_SPEED 2
#define SHIP_SPEED 1

int main()
{

    int ship_x = RIGHT_BOUND / 2;
    int ship_y = 0;

    int bullet_x = LEFT_BOUND;
    int bullet_y = ship_y - 1;

    int game_over = 0;

    // Game loop
    while (!game_over)
    {
        // Draw the screen
        system("clear");
        printf("----------------------------\n");
        printf("           /\n");
        printf("          ||||/\n");
        printf("           \__) \n");
        printf("Ship: (%d, %d)\n", ship_x, ship_y);
        printf("Bullet: (%d, %d)\n", bullet_x, bullet_y);
        printf("----------------------------\n");

        // Move the bullet
        bullet_x += BULLET_SPEED;

        // If the bullet reaches the right boundary, it bounces off
        if (bullet_x >= RIGHT_BOUND)
        {
            bullet_x = RIGHT_BOUND - 1;
        }

        // If the bullet reaches the ship, the game is over
        if (bullet_x == ship_x && bullet_y == ship_y)
        {
            game_over = 1;
        }

        // Move the ship
        ship_x += SHIP_SPEED;

        // If the ship reaches the left boundary, it bounces off
        if (ship_x <= LEFT_BOUND)
        {
            ship_x = LEFT_BOUND + 1;
        }

        // Pause the game
        sleep(1);
    }

    // Game over message
    system("clear");
    printf("Game Over!\n");

    return 0;
}