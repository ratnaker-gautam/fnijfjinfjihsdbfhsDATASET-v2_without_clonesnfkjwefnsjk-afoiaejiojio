//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dungeon dimensions
#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 25

// Types of tiles
enum TileType {
    TILE_FLOOR,
    TILE_WALL
};

// Tile structure
typedef struct Tile {
    enum TileType type;
} Tile;

// Dungeon map
Tile dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];

// Player position
int player_x = DUNGEON_WIDTH / 2;
int player_y = DUNGEON_HEIGHT / 2;

// Function to generate a procedural dungeon
void generate_dungeon() {
    // Initialize random number generator
    srand(time(NULL));

    // Set all tiles to floor and rim to wall
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x].type = (y == 0 || y == DUNGEON_HEIGHT - 1 || x == 0 || x == DUNGEON_WIDTH - 1) ? TILE_WALL : TILE_FLOOR;
        }
    }

    // Create random walls to form chambers and corridors
    for (int i = 0; i < 100; i++) {
        // Randomly place a wall
        int x = rand() % DUNGEON_WIDTH;
        int y = rand() % DUNGEON_HEIGHT;
        if (dungeon[y][x].type == TILE_FLOOR && (dungeon[y-1][x].type == TILE_WALL || dungeon[y+1][x].type == TILE_WALL || dungeon[y][x-1].type == TILE_WALL || dungeon[y][x+1].type == TILE_WALL)) {
            dungeon[y][x].type = TILE_WALL;
        }
    }
}

// Function to print the dungeon
void print_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            printf("%c", dungeon[y][x].type == TILE_FLOOR ? '.' : '#');
        }
        printf("\n");
    }
}

// Function to move the player
void move_player(char direction) {
    switch (direction) {
        case 'w':
            if (player_y > 0 && dungeon[player_y - 1][player_x].type == TILE_FLOOR) {
                player_y--;
            }
            break;
        case 's':
            if (player_y < DUNGEON_HEIGHT - 1 && dungeon[player_y + 1][player_x].type == TILE_FLOOR) {
                player_y++;
            }
            break;
        case 'a':
            if (player_x > 0 && dungeon[player_y][player_x - 1].type == TILE_FLOOR) {
                player_x--;
            }
            break;
        case 'd':
            if (player_x < DUNGEON_WIDTH - 1 && dungeon[player_y][player_x + 1].type == TILE_FLOOR) {
                player_x++;
            }
            break;
    }
}

// Main game loop
int main() {
    // Generate the dungeon
    generate_dungeon();

    // Print the dungeon
    print_dungeon();

    // Game loop
    while (1) {
        // Get player input
        char direction;
        printf("Enter a direction (w/s/a/d): ");
        scanf("%c", &direction);

        // Move the player
        move_player(direction);

        // Print the dungeon again
        print_dungeon();
    }

    return 0;
}