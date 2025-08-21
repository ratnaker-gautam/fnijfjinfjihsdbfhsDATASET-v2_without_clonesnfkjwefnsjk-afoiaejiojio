//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: accurate
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Map dimensions
#define MAP_WIDTH 80
#define MAP_HEIGHT 24

// Number of rooms
#define NUM_ROOMS 10

// Room dimensions
#define ROOM_MIN_WIDTH 4
#define ROOM_MAX_WIDTH 10
#define ROOM_MIN_HEIGHT 4
#define ROOM_MAX_HEIGHT 8

// Types of tiles
typedef enum {
    TILE_FLOOR,
    TILE_WALL,
    TILE_DOOR
} Tile;

// Map of tiles
Tile map[MAP_WIDTH][MAP_HEIGHT];

// Player position
int player_x, player_y;

// Function to generate a random number between two values
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a room
void generate_room(int x, int y, int width, int height) {
    for (int i = x; i < x + width; i++) {
        for (int j = y; j < y + height; j++) {
            map[i][j] = TILE_FLOOR;
        }
    }
}

// Function to generate a corridor between two rooms
void generate_corridor(int x1, int y1, int x2, int y2) {
    if (x1 == x2) {
        for (int i = y1; i < y2; i++) {
            map[x1][i] = TILE_FLOOR;
        }
    } else {
        for (int i = x1; i < x2; i++) {
            map[i][y1] = TILE_FLOOR;
        }
    }
}

// Function to generate the map
void generate_map() {
    // Initialize the map with walls
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            map[i][j] = TILE_WALL;
        }
    }

    // Generate rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        int x = rand_range(1, MAP_WIDTH - ROOM_MAX_WIDTH - 1);
        int y = rand_range(1, MAP_HEIGHT - ROOM_MAX_HEIGHT - 1);
        int width = rand_range(ROOM_MIN_WIDTH, ROOM_MAX_WIDTH);
        int height = rand_range(ROOM_MIN_HEIGHT, ROOM_MAX_HEIGHT);

        generate_room(x, y, width, height);
    }

    // Generate corridors
    for (int i = 0; i < NUM_ROOMS - 1; i++) {
        int x1 = rand_range(1, MAP_WIDTH - 1);
        int y1 = rand_range(1, MAP_HEIGHT - 1);
        int x2 = rand_range(1, MAP_WIDTH - 1);
        int y2 = rand_range(1, MAP_HEIGHT - 1);

        generate_corridor(x1, y1, x2, y2);
    }

    // Place the player
    player_x = 1;
    player_y = 1;
}

// Function to draw the map
void draw_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            switch (map[j][i]) {
                case TILE_FLOOR:
                    printf(".");
                    break;
                case TILE_WALL:
                    printf("#");
                    break;
                case TILE_DOOR:
                    printf("+");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to handle player input
void handle_input() {
    char input = getchar();

    switch (input) {
        case 'w':
            if (map[player_x][player_y - 1] != TILE_WALL) {
                player_y--;
            }
            break;
        case 's':
            if (map[player_x][player_y + 1] != TILE_WALL) {
                player_y++;
            }
            break;
        case 'a':
            if (map[player_x - 1][player_y] != TILE_WALL) {
                player_x--;
            }
            break;
        case 'd':
            if (map[player_x + 1][player_y] != TILE_WALL) {
                player_x++;
            }
            break;
    }
}

// Main game loop
int main() {
    srand(time(NULL));

    generate_map();

    while (1) {
        draw_map();
        handle_input();
    }

    return 0;
}