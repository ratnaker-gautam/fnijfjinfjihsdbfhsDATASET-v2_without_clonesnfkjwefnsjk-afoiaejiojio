//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: irregular
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 30

#define PLAYER_WIDTH 5
#define PLAYER_HEIGHT 2

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 1

#define ENEMY_WIDTH 10
#define ENEMY_HEIGHT 2

#define ENEMY_SPEED 5

#define BULLET_SPEED 10

#define PLAYER_SPEED 2

#define GAME_OVER_TEXT "GAME OVER!"

int main()
{
    // Initialize the game variables
    int player_x = SCREEN_WIDTH / 2 - PLAYER_WIDTH / 2;
    int player_y = SCREEN_HEIGHT - PLAYER_HEIGHT - 1;
    int bullet_x = player_x;
    int bullet_y = player_y;
    int enemy_x = 0;
    int enemy_y = 0;
    int enemy_speed = ENEMY_SPEED;
    int bullet_speed = BULLET_SPEED;
    int player_speed = PLAYER_SPEED;
    int game_over = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (!game_over)
    {
        // Draw the screen
        system("clear");
        for (int y = 0; y < SCREEN_HEIGHT; y++)
        {
            for (int x = 0; x < SCREEN_WIDTH; x++)
            {
                if (x == player_x && y == player_y)
                {
                    printf("P");
                }
                else if (x == enemy_x && y == enemy_y)
                {
                    printf("E");
                }
                else if (x == bullet_x && y == bullet_y)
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

        // Move the enemy
        enemy_x += enemy_speed;
        if (enemy_x >= SCREEN_WIDTH - ENEMY_WIDTH)
        {
            enemy_speed *= -1;
            enemy_y++;
        }

        // Move the bullet
        bullet_x += bullet_speed;
        if (bullet_x >= SCREEN_WIDTH - BULLET_WIDTH)
        {
            bullet_x = player_x;
            bullet_y = player_y;
        }

        // Check if the bullet has hit the enemy
        if (bullet_x == enemy_x && bullet_y == enemy_y)
        {
            enemy_speed = 0;
            game_over = 1;
        }

        // Check if the player has lost
        if (bullet_y >= SCREEN_HEIGHT - PLAYER_HEIGHT)
        {
            game_over = 1;
        }

        // Sleep for a while
        sleep(0.1);
    }

    // Game over message
    system("clear");
    printf("%s\n", GAME_OVER_TEXT);

    return 0;
}