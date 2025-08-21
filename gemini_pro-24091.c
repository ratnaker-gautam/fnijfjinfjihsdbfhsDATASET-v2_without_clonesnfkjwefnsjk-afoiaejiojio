//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multiplayer
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Player coordinates
int player_x, player_y;

// Map
char map[MAP_WIDTH][MAP_HEIGHT];

// Function to generate a random map
void generate_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            // Generate a random number between 0 and 9
            int rand_num = rand() % 10;

            // If the random number is less than 5, set the tile to a wall
            if (rand_num < 5) {
                map[i][j] = '#';
            }
            // Otherwise, set the tile to a floor
            else {
                map[i][j] = '.';
            }
        }
    }
}

// Function to print the map
void print_map() {
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

// Function to move the player
void move_player(int dx, int dy) {
    // Check if the player is trying to move into a wall
    if (map[player_x + dx][player_y + dy] == '#') {
        return;
    }

    // Move the player
    player_x += dx;
    player_y += dy;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the map
    generate_map();

    // Set the player's starting position
    player_x = MAP_WIDTH / 2;
    player_y = MAP_HEIGHT / 2;

    // Print the map
    print_map();

    // Main game loop
    while (1) {
        // Get the player's input
        char input = getchar();

        // Move the player based on the input
        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
        }

        // Print the map
        print_map();
    }

    return 0;
}