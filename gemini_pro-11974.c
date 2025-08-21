//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Structure to represent a player
typedef struct {
    int x;
    int y;
    int health;
} Player;

// Structure to represent an enemy
typedef struct {
    int x;
    int y;
    int health;
} Enemy;

// Array to store the game map
char map[WIDTH][HEIGHT];

// Function to initialize the game map
void initMap() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            map[i][j] = ' ';
        }
    }
}

// Function to generate a random number between min and max
int randRange(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a new player
Player newPlayer() {
    Player player;
    player.x = randRange(0, WIDTH - 1);
    player.y = randRange(0, HEIGHT - 1);
    player.health = 100;
    return player;
}

// Function to generate a new enemy
Enemy newEnemy() {
    Enemy enemy;
    enemy.x = randRange(0, WIDTH - 1);
    enemy.y = randRange(0, HEIGHT - 1);
    enemy.health = 100;
    return enemy;
}

// Function to draw the game map
void drawMap() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

// Function to move the player
void movePlayer(Player *player, int dx, int dy) {
    player->x += dx;
    player->y += dy;

    // Keep the player within the bounds of the map
    if (player->x < 0) {
        player->x = 0;
    } else if (player->x >= WIDTH) {
        player->x = WIDTH - 1;
    }
    if (player->y < 0) {
        player->y = 0;
    } else if (player->y >= HEIGHT) {
        player->y = HEIGHT - 1;
    }
}

// Function to move the enemy
void moveEnemy(Enemy *enemy, Player *player) {
    int dx = player->x - enemy->x;
    int dy = player->y - enemy->y;

    // Move the enemy towards the player
    if (abs(dx) > abs(dy)) {
        if (dx > 0) {
            enemy->x++;
        } else {
            enemy->x--;
        }
    } else {
        if (dy > 0) {
            enemy->y++;
        } else {
            enemy->y--;
        }
    }

    // Keep the enemy within the bounds of the map
    if (enemy->x < 0) {
        enemy->x = 0;
    } else if (enemy->x >= WIDTH) {
        enemy->x = WIDTH - 1;
    }
    if (enemy->y < 0) {
        enemy->y = 0;
    } else if (enemy->y >= HEIGHT) {
        enemy->y = HEIGHT - 1;
    }
}

// Function to handle collisions between the player and the enemy
void handleCollisions(Player *player, Enemy *enemy) {
    if (player->x == enemy->x && player->y == enemy->y) {
        // The player and the enemy have collided
        player->health -= 10;
        enemy->health -= 10;

        if (player->health <= 0) {
            // The player has died
            printf("You have died!\n");
            exit(0);
        } else if (enemy->health <= 0) {
            // The enemy has died
            printf("You have defeated the enemy!\n");
            exit(0);
        }
    }
}

// Main game loop
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the game map
    initMap();

    // Create a new player
    Player player = newPlayer();

    // Create a new enemy
    Enemy enemy = newEnemy();

    // Draw the initial game map
    drawMap();

    // Main game loop
    while (1) {
        // Get the player's input
        char input = getchar();

        // Move the player
        switch (input) {
            case 'w':
                movePlayer(&player, 0, -1);
                break;
            case 's':
                movePlayer(&player, 0, 1);
                break;
            case 'a':
                movePlayer(&player, -1, 0);
                break;
            case 'd':
                movePlayer(&player, 1, 0);
                break;
        }

        // Move the enemy
        moveEnemy(&enemy, &player);

        // Handle collisions between the player and the enemy
        handleCollisions(&player, &enemy);

        // Draw the updated game map
        drawMap();
    }

    return 0;
}