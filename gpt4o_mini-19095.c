//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUM_ENEMIES 5
#define MAX_ENEMY_HEALTH 30

typedef struct {
    char symbol;
    int health;
} Entity;

typedef struct {
    char grid[MAP_HEIGHT][MAP_WIDTH];
    Entity player;
    Entity enemies[NUM_ENEMIES];
} GameMap;

void initializeGame(GameMap *game) {
    // Initialize player
    game->player.symbol = '@';
    game->player.health = 100;

    // Initialize enemies
    for (int i = 0; i < NUM_ENEMIES; i++) {
        game->enemies[i].symbol = 'E';
        game->enemies[i].health = rand() % MAX_ENEMY_HEALTH + 10;
    }

    // Fill map with empty space
    for (int y = 0; y < MAP_HEIGHT; y++)
        for (int x = 0; x < MAP_WIDTH; x++)
            game->grid[y][x] = '.';

    // Place player at random position
    int playerX = rand() % MAP_WIDTH;
    int playerY = rand() % MAP_HEIGHT;
    game->grid[playerY][playerX] = game->player.symbol;

    // Place enemies at random positions
    for (int i = 0; i < NUM_ENEMIES; i++) {
        int enemyX, enemyY;
        do {
            enemyX = rand() % MAP_WIDTH;
            enemyY = rand() % MAP_HEIGHT;
        } while (game->grid[enemyY][enemyX] != '.'); // Ensure they don't overlap with player

        game->grid[enemyY][enemyX] = game->enemies[i].symbol;
    }
}

void printMap(GameMap *game) {
    printf("\n");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(game->grid[y][x]);
        }
        printf("\n");
    }
    printf("Player Health: %d\n", game->player.health);
}

void movePlayer(GameMap *game, int dx, int dy) {
    int playerX, playerY;
    for (int y = 0; y < MAP_HEIGHT; y++)
        for (int x = 0; x < MAP_WIDTH; x++)
            if (game->grid[y][x] == game->player.symbol) {
                playerX = x;
                playerY = y;
            }

    int newX = playerX + dx;
    int newY = playerY + dy;

    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT) {
        if (game->grid[newY][newX] == '.') {
            // Move the player
            game->grid[playerY][playerX] = '.';
            game->grid[newY][newX] = game->player.symbol;
        } else if (game->grid[newY][newX] == 'E') {
            // Encounter with enemy
            game->player.health -= 10; // Take damage from enemy
            printf("You encountered an enemy! You took 10 damage.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    GameMap game;
    initializeGame(&game);

    while (game.player.health > 0) {
        printMap(&game);
        printf("Enter your move (WASD): ");
        char move;
        scanf(" %c", &move);
        
        switch (move) {
            case 'w':
            case 'W':
                movePlayer(&game, 0, -1);
                break;
            case 'a':
            case 'A':
                movePlayer(&game, -1, 0);
                break;
            case 's':
            case 'S':
                movePlayer(&game, 0, 1);
                break;
            case 'd':
            case 'D':
                movePlayer(&game, 1, 0);
                break;
            default:
                printf("Invalid move! Use WASD.\n");
                break;
        }
    }

    printf("Game Over! You died.\n");
    return 0;
}