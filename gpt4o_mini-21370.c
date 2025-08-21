//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define PLAYER_SYMBOL '@'
#define FLOOR_SYMBOL '.'
#define WALL_SYMBOL '#'
#define NUM_MONSTERS 3

typedef struct {
    int x, y;
} Player;

typedef struct {
    char symbol;
    int x, y;
} Monster;

char map[MAP_HEIGHT][MAP_WIDTH];
Player player;
Monster monsters[NUM_MONSTERS];

void initializeMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (rand() % 100 < 20)  // 20% chance of being a wall
                map[y][x] = WALL_SYMBOL;
            else
                map[y][x] = FLOOR_SYMBOL;
        }
    }

    // Ensure player is set on a floor tile
    player.x = rand() % MAP_WIDTH;
    player.y = rand() % MAP_HEIGHT;
    while (map[player.y][player.x] != FLOOR_SYMBOL) {
        player.x = rand() % MAP_WIDTH;
        player.y = rand() % MAP_HEIGHT;
    }
    map[player.y][player.x] = PLAYER_SYMBOL;

    // Place monsters
    for (int i = 0; i < NUM_MONSTERS; i++) {
        monsters[i].x = rand() % MAP_WIDTH;
        monsters[i].y = rand() % MAP_HEIGHT;

        // Ensure monsters are not on walls and not on the player's position
        while (map[monsters[i].y][monsters[i].x] != FLOOR_SYMBOL || 
               (monsters[i].x == player.x && monsters[i].y == player.y)) {
            monsters[i].x = rand() % MAP_WIDTH;
            monsters[i].y = rand() % MAP_HEIGHT;
        }
        monsters[i].symbol = 'M';  // Monster symbol
        map[monsters[i].y][monsters[i].x] = monsters[i].symbol;
    }
}

void printMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    // Check bounds and wall collisions
    if (newX >= 0 && newX < MAP_WIDTH && newY >= 0 && newY < MAP_HEIGHT && map[newY][newX] != WALL_SYMBOL) {
        // Move the player
        map[player.y][player.x] = FLOOR_SYMBOL; // Clear the old position
        player.x = newX;
        player.y = newY;
        map[player.y][player.x] = PLAYER_SYMBOL; // Set the new position
    }
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    initializeMap();
    char command;

    while (1) {
        printMap();
        printf("Enter your command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command);

        if (command == 'q')
            break;
        
        switch (command) {
            case 'w': movePlayer(0, -1); break; // Up
            case 's': movePlayer(0, 1); break;  // Down
            case 'a': movePlayer(-1, 0); break; // Left
            case 'd': movePlayer(1, 0); break;  // Right
            default: printf("Invalid command!\n");
        }
    }

    return 0;
}