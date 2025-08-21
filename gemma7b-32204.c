//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 20

// Define the grid
int grid[GRID_SIZE][GRID_SIZE];

// Define the invader
int invader_x = 0;
int invader_y = 0;

// Define the invader's direction
int invader_dir = 1;

// Define the bullet
int bullet_x = -1;
int bullet_y = -1;

// Define the game over flag
int game_over = 0;

void draw_grid()
{
    for (int y = 0; y < GRID_SIZE; y++)
    {
        for (int x = 0; x < GRID_SIZE; x++)
        {
            printf("%c ", grid[x][y]);
        }
        printf("\n");
    }
}

void move_invader()
{
    switch (invader_dir)
    {
        case 1:
            invader_x++;
            break;
        case 2:
            invader_x--;
            break;
        case 3:
            invader_y++;
            break;
        case 4:
            invader_y--;
            break;
    }

    if (invader_x >= GRID_SIZE - 1)
    {
        invader_dir = 2;
    }
    else if (invader_x <= 0)
    {
        invader_dir = 1;
    }
    if (invader_y >= GRID_SIZE - 1)
    {
        invader_dir = 4;
    }
    else if (invader_y <= 0)
    {
        invader_dir = 3;
    }
}

void shoot_bullet()
{
    bullet_x = invader_x;
    bullet_y = invader_y;
}

void update_grid()
{
    // Clear the bullet space
    grid[bullet_x][bullet_y] = ' ';

    // Move the bullet
    bullet_x++;

    // Check if the bullet has hit the invader
    if (grid[bullet_x][bullet_y] == '#')
    {
        // Game over
        game_over = 1;
    }

    // Draw the bullet
    grid[bullet_x][bullet_y] = '*';
}

int main()
{
    // Initialize the grid
    for (int y = 0; y < GRID_SIZE; y++)
    {
        for (int x = 0; x < GRID_SIZE; x++)
        {
            grid[x][y] = ' ';
        }
    }

    // Place the invader
    grid[invader_x][invader_y] = '#';

    // Start the game loop
    while (!game_over)
    {
        draw_grid();
        move_invader();
        shoot_bullet();
        update_grid();
    }

    // Game over screen
    draw_grid();
    printf("Game Over!");

    return 0;
}