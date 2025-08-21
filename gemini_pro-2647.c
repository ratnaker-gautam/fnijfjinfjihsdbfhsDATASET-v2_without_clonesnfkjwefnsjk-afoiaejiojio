//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: peaceful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Map size
#define WIDTH 80
#define HEIGHT 25

// Tile types
enum {
    WALL,
    FLOOR,
    GRASS,
    WATER
};

// Map
int map[HEIGHT][WIDTH];

// Player position
int playerX, playerY;

// Generate a random map
void generateMap() {
    // Seed random number generator
    srand(time(NULL));

    // Loop through each tile and randomly assign a type
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int tileType = rand() % 4;
            map[y][x] = tileType;
        }
    }
}

// Draw the map
void drawMap() {
    // Loop through each tile and print the corresponding character
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            switch (map[y][x]) {
                case WALL: printf("#"); break;
                case FLOOR: printf("."); break;
                case GRASS: printf("`"); break;
                case WATER: printf("~"); break;
            }
        }
        printf("\n");
    }
}

// Move the player
void movePlayer(int dx, int dy) {
    // Check if the player can move in the given direction
    if (map[playerY + dy][playerX + dx] != WALL) {
        // Move the player
        playerX += dx;
        playerY += dy;
    }
}

// Main game loop
int main() {
    // Generate the map
    generateMap();

    // Set the player position
    playerX = 0;
    playerY = 0;

    // Game loop
    while (1) {
        // Draw the map
        drawMap();

        // Get the player's input
        char input = getchar();

        // Move the player based on the input
        switch (input) {
            case 'w': movePlayer(0, -1); break;
            case 's': movePlayer(0, 1); break;
            case 'a': movePlayer(-1, 0); break;
            case 'd': movePlayer(1, 0); break;
        }
    }

    return 0;
}