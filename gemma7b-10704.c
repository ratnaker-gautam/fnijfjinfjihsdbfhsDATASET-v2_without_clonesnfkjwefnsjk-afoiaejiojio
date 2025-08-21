//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define BULLET_WIDTH 5
#define BULLET_HEIGHT 1

#define SHIP_WIDTH 5
#define SHIP_HEIGHT 3

#define SHIP_SPEED 2
#define BULLET_SPEED 3

int main()
{
    // Initialize the game variables
    int ship_x = SCREEN_WIDTH / 2;
    int ship_y = SCREEN_HEIGHT - SHIP_HEIGHT - 1;
    int bullet_x = ship_x;
    int bullet_y = ship_y - BULLET_HEIGHT;
    int bullets[10] = {0};
    int bullet_count = 0;

    // Display the game screen
    system("clear");
    for (int y = 0; y < SCREEN_HEIGHT; y++)
    {
        for (int x = 0; x < SCREEN_WIDTH; x++)
        {
            if (x == ship_x && y == ship_y)
            {
                printf("S");
            }
            else if (bullets[bullet_count] && x == bullets[bullet_count] && y == bullet_y)
            {
                printf("B");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }

    // Handle the user input
    char input = getchar();

    // Move the ship
    switch (input)
    {
        case 'a':
            ship_x--;
            break;
        case 'd':
            ship_x++;
            break;
        case 's':
            ship_y++;
            break;
    }

    // Fire a bullet
    if (input == 'f')
    {
        bullets[bullet_count] = bullet_x;
        bullets[bullet_count + 1] = bullet_y;
        bullet_count++;
    }

    // Update the bullet's position
    bullet_x += BULLET_SPEED;

    // Check if the bullet has reached the edge of the screen
    if (bullet_x >= SCREEN_WIDTH || bullet_x < 0)
    {
        bullets[bullet_count] = -1;
    }

    // Check if the bullet has collided with the ship
    if (bullets[bullet_count] == ship_x && bullets[bullet_count + 1] == ship_y)
    {
        printf("Game Over!");
        exit(0);
    }

    // Display the game screen again
    system("clear");
    for (int y = 0; y < SCREEN_HEIGHT; y++)
    {
        for (int x = 0; x < SCREEN_WIDTH; x++)
        {
            if (x == ship_x && y == ship_y)
            {
                printf("S");
            }
            else if (bullets[bullet_count] && x == bullets[bullet_count] && y == bullet_y)
            {
                printf("B");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }

    return 0;
}