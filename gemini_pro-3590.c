//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: modular
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Define the map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Define the player's position
int player_x, player_y;

// Define the dungeon map
char map[MAP_HEIGHT][MAP_WIDTH];

// Function to generate a random dungeon map
void generate_map() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            // Generate a random character for the map
            map[i][j] = rand() % 2 == 0 ? '.' : '#';
        }
    }

    // Place the player in the center of the map
    player_x = MAP_WIDTH / 2;
    player_y = MAP_HEIGHT / 2;
}

// Function to move the player
void move_player(int dx, int dy) {
    // Check if the player can move in the given direction
    if (map[player_y + dy][player_x + dx] == '.') {
        // Move the player
        player_x += dx;
        player_y += dy;
    }
}

// Function to draw the map
void draw_map() {
    // Clear the screen
    system("clear");

    // Draw the map
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            // Draw the character at the current position
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    // Draw the player
    printf("Player: (%d, %d)\n", player_x, player_y);
}

// Function to handle player input
void handle_input() {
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
}

// Main game loop
int main() {
    // Generate the dungeon map
    generate_map();

    // Draw the map
    draw_map();

    // Handle player input
    while (1) {
        handle_input();
        draw_map();
    }

    return 0;
}