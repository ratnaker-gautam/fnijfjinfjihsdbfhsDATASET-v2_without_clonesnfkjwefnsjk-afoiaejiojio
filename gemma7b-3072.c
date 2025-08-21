//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

#define PLAYER_SHIP_SIZE 3
#define BULLET_SIZE 1

typedef struct Ship
{
    int x;
    int y;
    int direction;
    int bullets[BULLET_SIZE];
    int num_bullets;
} Ship;

Ship player_ship;
Ship invader_ships[5];

void draw_board()
{
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            if (x == player_ship.x && y == player_ship.y)
            {
                printf("P");
            }
            else if (invader_ships[0].x == x && invader_ships[0].y == y)
            {
                printf("I");
            }
            else
            {
                printf(".");
            }
        }
        printf("\n");
    }
}

void move_player_ship()
{
    switch (player_ship.direction)
    {
        case 0:
            player_ship.x--;
            break;
        case 1:
            player_ship.x++;
            break;
        case 2:
            player_ship.y--;
            break;
        case 3:
            player_ship.y++;
            break;
    }
}

void shoot_bullet()
{
    player_ship.bullets[player_ship.num_bullets++] = 1;
}

void move_invaders()
{
    for (int i = 0; i < 5; i++)
    {
        invader_ships[i].x++;
        if (invader_ships[i].x == WIDTH)
        {
            invader_ships[i].x = 0;
            invader_ships[i].y++;
        }
    }
}

int main()
{
    srand(time(NULL));

    // Initialize the player ship
    player_ship.x = WIDTH / 2;
    player_ship.y = HEIGHT - 1;
    player_ship.direction = 0;
    player_ship.num_bullets = 0;

    // Initialize the invader ships
    for (int i = 0; i < 5; i++)
    {
        invader_ships[i].x = rand() % WIDTH;
        invader_ships[i].y = 0;
    }

    // Game loop
    while (1)
    {
        draw_board();
        move_player_ship();
        shoot_bullet();
        move_invaders();

        // Check if the player ship has been destroyed
        if (invader_ships[0].x == player_ship.x && invader_ships[0].y == player_ship.y)
        {
            printf("GAME OVER!");
            break;
        }

        // Check if the invader ships have reached the bottom of the screen
        for (int i = 0; i < 5; i++)
        {
            if (invader_ships[i].y == HEIGHT - 1)
            {
                printf("GAME OVER!");
                break;
            }
        }

        // Pause
        sleep(1);
    }

    return 0;
}