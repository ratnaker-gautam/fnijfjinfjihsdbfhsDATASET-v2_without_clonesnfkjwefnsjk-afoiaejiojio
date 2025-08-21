//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define MAP_WIDTH 80
#define MAP_HEIGHT 25
#define PLAYER_X 40
#define PLAYER_Y 12

// Structs
typedef struct {
    int x;
    int y;
    char symbol;
} Entity;

// Function prototypes
void init_map(char map[][MAP_WIDTH]);
void print_map(char map[][MAP_WIDTH]);
void move_player(char map[][MAP_WIDTH], Entity *player, int dx, int dy);
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the map
    char map[MAP_HEIGHT][MAP_WIDTH];
    init_map(map);

    // Create the player
    Entity player = {PLAYER_X, PLAYER_Y, '@'};

    // Main game loop
    while (1) {
        // Get the player's input
        int dx = 0, dy = 0;
        char input = getchar();
        switch (input) {
            case 'w':
                dy = -1;
                break;
            case 's':
                dy = 1;
                break;
            case 'a':
                dx = -1;
                break;
            case 'd':
                dx = 1;
                break;
            case 'q':
                return 0;
        }

        // Move the player
        move_player(map, &player, dx, dy);

        // Print the map
        print_map(map);
    }

    return 0;
}

// Initializes the map with walls and open spaces
void init_map(char map[][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                map[i][j] = '#';
            } else {
                map[i][j] = '.';
            }
        }
    }
}

// Prints the map to the console
void print_map(char map[][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

// Moves the player in the given direction
void move_player(char map[][MAP_WIDTH], Entity *player, int dx, int dy) {
    // Check if the player can move in the given direction
    if (map[player->y + dy][player->x + dx] != '#') {
        // Move the player
        player->x += dx;
        player->y += dy;
    }
}