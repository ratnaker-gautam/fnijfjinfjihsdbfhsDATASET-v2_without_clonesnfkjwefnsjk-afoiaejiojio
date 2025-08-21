//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAP_WIDTH 80
#define MAP_HEIGHT 25
#define MAX_ROOMS 10

// Tile types
#define TILE_WALL '#'
#define TILE_FLOOR '.'
#define TILE_PLAYER '@'
#define TILE_ENEMY 'E'
#define TILE_STAIRS '>'

// Game state
struct GameState {
    char map[MAP_HEIGHT][MAP_WIDTH];
    int playerX;
    int playerY;
    int numEnemies;
};

// Function prototypes
void generateMap(struct GameState *state);
void placePlayer(struct GameState *state);
void placeEnemies(struct GameState *state);
void placeStairs(struct GameState *state);
void printMap(struct GameState *state);
void movePlayer(struct GameState *state, int dx, int dy);
int isWall(struct GameState *state, int x, int y);
int isEnemy(struct GameState *state, int x, int y);
int isStairs(struct GameState *state, int x, int y);

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create game state
    struct GameState state;

    // Generate map
    generateMap(&state);

    // Place player
    placePlayer(&state);

    // Place enemies
    placeEnemies(&state);

    // Place stairs
    placeStairs(&state);

    // Print map
    printMap(&state);

    // Game loop
    while (1) {
        // Get player input
        char input = getchar();

        // Move player
        switch (input) {
            case 'w':
                movePlayer(&state, 0, -1);
                break;
            case 'a':
                movePlayer(&state, -1, 0);
                break;
            case 's':
                movePlayer(&state, 0, 1);
                break;
            case 'd':
                movePlayer(&state, 1, 0);
                break;
        }

        // Print map
        printMap(&state);

        // Check if player has won
        if (isStairs(&state, state.playerX, state.playerY)) {
            printf("You win!\n");
            break;
        }
    }

    return 0;
}

void generateMap(struct GameState *state) {
    // Fill map with walls
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            state->map[y][x] = TILE_WALL;
        }
    }

    // Create rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        // Get room dimensions
        int width = rand() % 10 + 5;
        int height = rand() % 10 + 5;

        // Get room position
        int x = rand() % (MAP_WIDTH - width - 1) + 1;
        int y = rand() % (MAP_HEIGHT - height - 1) + 1;

        // Create room
        for (int j = y; j < y + height; j++) {
            for (int k = x; k < x + width; k++) {
                state->map[j][k] = TILE_FLOOR;
            }
        }
    }
}

void placePlayer(struct GameState *state) {
    // Find a random floor tile
    while (1) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;

        if (state->map[y][x] == TILE_FLOOR) {
            state->playerX = x;
            state->playerY = y;
            break;
        }
    }
}

void placeEnemies(struct GameState *state) {
    // Place a random number of enemies
    state->numEnemies = rand() % 10 + 1;

    for (int i = 0; i < state->numEnemies; i++) {
        // Find a random floor tile
        while (1) {
            int x = rand() % MAP_WIDTH;
            int y = rand() % MAP_HEIGHT;

            if (state->map[y][x] == TILE_FLOOR) {
                state->map[y][x] = TILE_ENEMY;
                break;
            }
        }
    }
}

void placeStairs(struct GameState *state) {
    // Find a random floor tile
    while (1) {
        int x = rand() % MAP_WIDTH;
        int y = rand() % MAP_HEIGHT;

        if (state->map[y][x] == TILE_FLOOR) {
            state->map[y][x] = TILE_STAIRS;
            break;
        }
    }
}

void printMap(struct GameState *state) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == state->playerX && y == state->playerY) {
                printf("%c", TILE_PLAYER);
            } else {
                printf("%c", state->map[y][x]);
            }
        }
        printf("\n");
    }
}

void movePlayer(struct GameState *state, int dx, int dy) {
    // Check if new position is valid
    if (!isWall(state, state->playerX + dx, state->playerY + dy)) {
        // Move player
        state->map[state->playerY][state->playerX] = TILE_FLOOR;
        state->playerX += dx;
        state->playerY += dy;
        state->map[state->playerY][state->playerX] = TILE_PLAYER;
    }
}

int isWall(struct GameState *state, int x, int y) {
    return state->map[y][x] == TILE_WALL;
}

int isEnemy(struct GameState *state, int x, int y) {
    return state->map[y][x] == TILE_ENEMY;
}

int isStairs(struct GameState *state, int x, int y) {
    return state->map[y][x] == TILE_STAIRS;
}