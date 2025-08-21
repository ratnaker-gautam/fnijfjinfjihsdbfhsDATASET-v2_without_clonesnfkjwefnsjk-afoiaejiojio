//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Game constants
#define WIDTH 80
#define HEIGHT 25
#define PLAYER_X 40
#define PLAYER_Y 20
#define ENEMY_COUNT 5
#define ENEMY_SPEED 1
#define ENEMY_FIRE_RATE 0.5

// Game variables
int player_x = PLAYER_X;
int player_y = PLAYER_Y;
int enemies[ENEMY_COUNT][2];
double enemy_speed = ENEMY_SPEED;
double enemy_fire_rate = ENEMY_FIRE_RATE;
int score = 0;
int lives = 3;

// Function prototypes
void init_game();
void draw_game();
void update_game();
int check_collisions();
void game_over();

// Main game loop
int main()
{
    init_game();

    while (1)
    {
        draw_game();
        update_game();

        if (check_collisions())
        {
            game_over();
        }
    }

    return 0;
}

// Initialize the game
void init_game()
{
    // Initialize random number generator
    srand(time(NULL));

    // Place the player in the center of the screen
    player_x = PLAYER_X;
    player_y = PLAYER_Y;

    // Initialize the enemies
    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        enemies[i][0] = rand() % WIDTH;
        enemies[i][1] = rand() % HEIGHT;
    }
}

// Draw the game
void draw_game()
{
    // Clear the screen
    system("clear");

    // Draw the player
    printf("@");

    // Draw the enemies
    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        printf("E");
    }

    // Draw the score
    printf("Score: %d", score);

    // Draw the lives
    printf("Lives: %d", lives);
}

// Update the game
void update_game()
{
    // Get the user input
    char input = getchar();

    // Move the player
    switch (input)
    {
    case 'w':
        player_y--;
        break;
    case 'a':
        player_x--;
        break;
    case 's':
        player_y++;
        break;
    case 'd':
        player_x++;
        break;
    }

    // Move the enemies
    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        enemies[i][0] += (rand() % 3 - 1) * enemy_speed;
        enemies[i][1] += (rand() % 3 - 1) * enemy_speed;

        // Wrap the enemies around the screen
        if (enemies[i][0] < 0)
        {
            enemies[i][0] = WIDTH - 1;
        }
        else if (enemies[i][0] >= WIDTH)
        {
            enemies[i][0] = 0;
        }
        if (enemies[i][1] < 0)
        {
            enemies[i][1] = HEIGHT - 1;
        }
        else if (enemies[i][1] >= HEIGHT)
        {
            enemies[i][1] = 0;
        }
    }

    // Check for collisions
    if (check_collisions())
    {
        game_over();
    }
}

// Check for collisions
int check_collisions()
{
    // Check for collision between the player and an enemy
    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        if (player_x == enemies[i][0] && player_y == enemies[i][1])
        {
            return 1;
        }
    }

    return 0;
}

// Game over
void game_over()
{
    // Print the game over message
    printf("Game over!\n");

    // Exit the game
    exit(0);
}