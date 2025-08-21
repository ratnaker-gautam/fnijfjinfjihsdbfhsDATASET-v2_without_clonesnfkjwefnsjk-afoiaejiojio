//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Starfield data structure
typedef struct {
    int x, y;
} Star;

// Player data structure
typedef struct {
    int x, y;
    int dx, dy;
} Player;

// Enemy data structure
typedef struct {
    int x, y;
    int dx, dy;
} Enemy;

// Function to generate a random star
Star generateStar() {
    Star star;
    star.x = rand() % WIDTH;
    star.y = rand() % HEIGHT;
    return star;
}

// Function to generate a random player
Player generatePlayer() {
    Player player;
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.dx = 0;
    player.dy = 0;
    return player;
}

// Function to generate a random enemy
Enemy generateEnemy() {
    Enemy enemy;
    enemy.x = rand() % WIDTH;
    enemy.y = rand() % HEIGHT;
    enemy.dx = rand() % 3 - 1;
    enemy.dy = rand() % 3 - 1;
    return enemy;
}

// Function to draw the starfield
void drawStarfield(Star stars[], int numStars) {
    for (int i = 0; i < numStars; i++) {
        printf("*");
    }
}

// Function to draw the player
void drawPlayer(Player player) {
    printf("@");
}

// Function to draw the enemy
void drawEnemy(Enemy enemy) {
    printf("E");
}

// Function to update the player's position
void updatePlayer(Player *player) {
    player->x += player->dx;
    player->y += player->dy;

    // Wrap around the edges of the screen
    if (player->x < 0) {
        player->x = WIDTH - 1;
    } else if (player->x >= WIDTH) {
        player->x = 0;
    }
    if (player->y < 0) {
        player->y = HEIGHT - 1;
    } else if (player->y >= HEIGHT) {
        player->y = 0;
    }
}

// Function to update the enemy's position
void updateEnemy(Enemy *enemy) {
    enemy->x += enemy->dx;
    enemy->y += enemy->dy;

    // Wrap around the edges of the screen
    if (enemy->x < 0) {
        enemy->x = WIDTH - 1;
    } else if (enemy->x >= WIDTH) {
        enemy->x = 0;
    }
    if (enemy->y < 0) {
        enemy->y = HEIGHT - 1;
    } else if (enemy->y >= HEIGHT) {
        enemy->y = 0;
    }
}

// Function to check for collisions between the player and the enemy
int checkCollision(Player player, Enemy enemy) {
    return player.x == enemy.x && player.y == enemy.y;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the starfield
    Star stars[100];
    for (int i = 0; i < 100; i++) {
        stars[i] = generateStar();
    }

    // Create the player
    Player player = generatePlayer();

    // Create the enemy
    Enemy enemy = generateEnemy();

    // Main game loop
    while (1) {
        // Clear the screen
        printf("\033[2J\033[H");

        // Draw the starfield
        drawStarfield(stars, 100);

        // Draw the player
        drawPlayer(player);

        // Draw the enemy
        drawEnemy(enemy);

        // Update the player's position
        updatePlayer(&player);

        // Update the enemy's position
        updateEnemy(&enemy);

        // Check for collisions between the player and the enemy
        if (checkCollision(player, enemy)) {
            // Game over!
            printf("Game over!\n");
            break;
        }

        // Sleep for a bit
        usleep(10000);
    }

    return 0;
}