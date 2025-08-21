//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: post-apocalyptic
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <time.h>

// Map dimensions
#define MAP_WIDTH  64
#define MAP_HEIGHT 64

// Tile types
#define TILE_EMPTY     0
#define TILE_WALL      1
#define TILE_PLAYER    2
#define TILE_ENEMY     3

// Direction enum
typedef enum {
    DIR_NORTH,
    DIR_EAST,
    DIR_SOUTH,
    DIR_WEST
} Direction;

// Map data
uint8_t map[MAP_WIDTH * MAP_HEIGHT];

// Player position
int player_x;
int player_y;

// Enemy positions
int enemy_positions[10][2];
int num_enemies = 0;

// Function to generate a random map
void generate_map() {
    // Seed the random number generator
    srand(time(NULL));

    // Fill the map with empty tiles
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
        map[i] = TILE_EMPTY;
    }

    // Generate some walls
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
        if (rand() % 10 == 0) {
            map[i] = TILE_WALL;
        }
    }

    // Generate the player position
    player_x = rand() % MAP_WIDTH;
    player_y = rand() % MAP_HEIGHT;
    map[player_y * MAP_WIDTH + player_x] = TILE_PLAYER;

    // Generate some enemies
    for (int i = 0; i < 10; i++) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;
        if (map[y * MAP_WIDTH + x] == TILE_EMPTY && x != player_x && y != player_y) {
            map[y * MAP_WIDTH + x] = TILE_ENEMY;
            enemy_positions[num_enemies][0] = x;
            enemy_positions[num_enemies][1] = y;
            num_enemies++;
        }
    }
}

// Function to print the map
void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            switch (map[y * MAP_WIDTH + x]) {
                case TILE_EMPTY:
                    printf(" ");
                    break;
                case TILE_WALL:
                    printf("#");
                    break;
                case TILE_PLAYER:
                    printf("@");
                    break;
                case TILE_ENEMY:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to move the player or the enemy
int move(int x, int y, Direction dir) {
    int new_x = x;
    int new_y = y;

    switch (dir) {
        case DIR_NORTH:
            new_y--;
            break;
        case DIR_EAST:
            new_x++;
            break;
        case DIR_SOUTH:
            new_y++;
            break;
        case DIR_WEST:
            new_x--;
            break;
    }

    // Check if the new position is valid
    if (new_x < 0 || new_x >= MAP_WIDTH || new_y < 0 || new_y >= MAP_HEIGHT || map[new_y * MAP_WIDTH + new_x] == TILE_WALL) {
        return 0;
    }

    // Move the player or the enemy to the new position
    map[y * MAP_WIDTH + x] = TILE_EMPTY;
    map[new_y * MAP_WIDTH + new_x] = TILE_PLAYER;
    player_x = new_x;
    player_y = new_y;

    return 1;
}

// Function to find the shortest path from the player to the nearest enemy
int find_path() {
    // Create a queue to store the tiles to be visited
    int queue[MAP_WIDTH * MAP_HEIGHT];
    int head = 0;
    int tail = 0;

    // Create a visited array to keep track of the tiles that have already been visited
    int visited[MAP_WIDTH * MAP_HEIGHT];
    for (int i = 0; i < MAP_WIDTH * MAP_HEIGHT; i++) {
        visited[i] = 0;
    }

    // Add the player's position to the queue
    queue[tail++] = player_y * MAP_WIDTH + player_x;
    visited[player_y * MAP_WIDTH + player_x] = 1;

    // While the queue is not empty
    while (head != tail) {
        // Get the next tile to be visited from the queue
        int current_tile = queue[head++];

        // Check if the current tile is an enemy
        if (map[current_tile] == TILE_ENEMY) {
            // Return the number of steps taken to reach the enemy
            return head - 1;
        }

        // Add the neighbors of the current tile to the queue
        int x = current_tile % MAP_WIDTH;
        int y = current_tile / MAP_WIDTH;
        if (x > 0 && !visited[(y * MAP_WIDTH + x - 1)]) {
            queue[tail++] = y * MAP_WIDTH + x - 1;
            visited[y * MAP_WIDTH + x - 1] = 1;
        }
        if (y > 0 && !visited[((y - 1) * MAP_WIDTH + x)]) {
            queue[tail++] = (y - 1) * MAP_WIDTH + x;
            visited[(y - 1) * MAP_WIDTH + x] = 1;
        }
        if (x < MAP_WIDTH - 1 && !visited[(y * MAP_WIDTH + x + 1)]) {
            queue[tail++] = y * MAP_WIDTH + x + 1;
            visited[y * MAP_WIDTH + x + 1] = 1;
        }
        if (y < MAP_HEIGHT - 1 && !visited[((y + 1) * MAP_WIDTH + x)]) {
            queue[tail++] = (y + 1) * MAP_WIDTH + x;
            visited[(y + 1) * MAP_WIDTH + x] = 1;
        }
    }

    // Return -1 if no path to enemy found
    return -1;
}

int main() {
    // Generate the map
    generate_map();

    // Print the map
    print_map();

    // Find the shortest path to the nearest enemy
    int steps = find_path();

    // Print the number of steps taken
    printf("Number of steps to nearest enemy: %d\n", steps);

    return 0;
}