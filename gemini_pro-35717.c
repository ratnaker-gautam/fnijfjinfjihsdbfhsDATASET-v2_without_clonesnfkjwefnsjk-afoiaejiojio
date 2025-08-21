//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Define the player struct
typedef struct {
    int x;
    int y;
    int health;
} Player;

// Define the enemy struct
typedef struct {
    int x;
    int y;
    int health;
} Enemy;

// Define the map struct
typedef struct {
    char grid[WIDTH][HEIGHT];
} Map;

// Initialize the map
void initMap(Map *map) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            map->grid[i][j] = ' ';
        }
    }
}

// Draw the map
void drawMap(Map *map, Player *player, Enemy *enemy) {
    // Clear the screen
    printf("\033[2J");

    // Draw the map
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == player->x && j == player->y) {
                printf("@");
            } else if (i == enemy->x && j == enemy->y) {
                printf("E");
            } else {
                printf("%c", map->grid[i][j]);
            }
        }
        printf("\n");
    }
}

// Move the player
void movePlayer(Player *player, char direction) {
    switch (direction) {
        case 'w':
            player->y--;
            break;
        case 's':
            player->y++;
            break;
        case 'a':
            player->x--;
            break;
        case 'd':
            player->x++;
            break;
    }
}

// Move the enemy
void moveEnemy(Enemy *enemy, Player *player) {
    int dx = player->x - enemy->x;
    int dy = player->y - enemy->y;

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
}

// Check for collision
int checkCollision(Player *player, Enemy *enemy) {
    return player->x == enemy->x && player->y == enemy->y;
}

// Main game loop
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the map
    Map map;
    initMap(&map);

    // Create the player
    Player player;
    player.x = WIDTH / 2;
    player.y = HEIGHT / 2;
    player.health = 100;

    // Create the enemy
    Enemy enemy;
    enemy.x = rand() % WIDTH;
    enemy.y = rand() % HEIGHT;
    enemy.health = 100;

    // Main game loop
    while (player.health > 0 && enemy.health > 0) {
        // Draw the map
        drawMap(&map, &player, &enemy);

        // Get the player's input
        char direction = getchar();

        // Move the player
        movePlayer(&player, direction);

        // Move the enemy
        moveEnemy(&enemy, &player);

        // Check for collision
        if (checkCollision(&player, &enemy)) {
            player.health -= 10;
            enemy.health -= 10;
        }
    }

    // Print the game over message
    if (player.health <= 0) {
        printf("Game over! You lose.\n");
    } else {
        printf("Game over! You win.\n");
    }

    return 0;
}