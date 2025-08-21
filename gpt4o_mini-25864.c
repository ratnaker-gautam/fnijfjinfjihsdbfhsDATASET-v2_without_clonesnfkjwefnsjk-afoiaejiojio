//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ENEMIES 5
#define MAX_ITEMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    char symbol;
    int health;
} Player;

typedef struct {
    Position pos;
    char symbol;
} Enemy;

typedef struct {
    Position pos;
    char symbol;
} Item;

char gameMap[MAP_HEIGHT][MAP_WIDTH];

Player player;
Enemy enemies[MAX_ENEMIES];
Item items[MAX_ITEMS];

void initializeGame() {
    // Initialize map with walls and empty spaces
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1) {
                gameMap[y][x] = '#'; // Wall
            } else {
                gameMap[y][x] = '.'; // Empty space
            }
        }
    }
    
    // Initialize player
    player.pos.x = 1;
    player.pos.y = 1;
    player.symbol = 'P';
    player.health = 100;

    srand(time(NULL));
    
    // Generate enemies
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].pos.x = rand() % (MAP_WIDTH - 2) + 1;
        enemies[i].pos.y = rand() % (MAP_HEIGHT - 2) + 1;
        enemies[i].symbol = 'E';
        if (gameMap[enemies[i].pos.y][enemies[i].pos.x] != '.') {
            i--; // Regenerate position if there's an obstacle
        } else {
            gameMap[enemies[i].pos.y][enemies[i].pos.x] = enemies[i].symbol;
        }
    }
    
    // Generate items
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].pos.x = rand() % (MAP_WIDTH - 2) + 1;
        items[i].pos.y = rand() % (MAP_HEIGHT - 2) + 1;
        items[i].symbol = 'I';
        if (gameMap[items[i].pos.y][items[i].pos.x] != '.') {
            i--; // Regenerate position if there's an obstacle
        } else {
            gameMap[items[i].pos.y][items[i].pos.x] = items[i].symbol;
        }
    }
}

void drawMap() {
    system("clear"); // clear the terminal on Linux
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == player.pos.x && y == player.pos.y) {
                printf("%c", player.symbol);
            } else {
                printf("%c", gameMap[y][x]);
            }
        }
        printf("\n");
    }
    printf("Health: %d\n", player.health);
}

void movePlayer(int dx, int dy) {
    int new_x = player.pos.x + dx;
    int new_y = player.pos.y + dy;
    
    if (gameMap[new_y][new_x] != '#') {
        gameMap[player.pos.y][player.pos.x] = '.'; // Clear old position
        player.pos.x = new_x;
        player.pos.y = new_y;
        // Check for enemies
        for (int i = 0; i < MAX_ENEMIES; i++) {
            if (enemies[i].pos.x == player.pos.x && enemies[i].pos.y == player.pos.y) {
                player.health -= 10; // lose health on collision
                printf("Ouch! You have been attacked. Health is now: %d\n", player.health);
            }
        }
        
        // Check for items
        for (int i = 0; i < MAX_ITEMS; i++) {
            if (items[i].pos.x == player.pos.x && items[i].pos.y == player.pos.y) {
                player.health += 10; // gain health from item
                printf("You found a health potion! Health is now: %d\n", player.health);
                gameMap[player.pos.y][player.pos.x] = '.'; // Remove item after collecting
                items[i].pos.x = -1; // Mark item as collected
                items[i].pos.y = -1;
            }
        }
    }
}

int main() {
    char command;
    initializeGame();
    
    while (player.health > 0) {
        drawMap();
        printf("Move (W=up, A=left, S=down, D=right, Q=quit): ");
        scanf(" %c", &command);
        
        switch (command) {
            case 'w': case 'W': movePlayer(0, -1); break;
            case 'a': case 'A': movePlayer(-1, 0); break;
            case 's': case 'S': movePlayer(0, 1); break;
            case 'd': case 'D': movePlayer(1, 0); break;
            case 'q': case 'Q': player.health = 0; break; // Quit
            default: printf("Invalid command!\n");
        }
    }
    
    printf("Game Over! Your final health was %d.\n", player.health);
    return 0;
}