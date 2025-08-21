//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game map size
#define MAP_WIDTH 80
#define MAP_HEIGHT 25

// Define the player character
typedef struct {
    int x;
    int y;
} player_t;

// Define the dungeon level
typedef struct {
    char map[MAP_WIDTH][MAP_HEIGHT];
    player_t player;
} level_t;

// Function to generate a level
void generate_level(level_t *level) {
    // Set all map tiles to empty
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            level->map[i][j] = '.';
        }
    }

    // Place the player in the center of the map
    level->player.x = MAP_WIDTH / 2;
    level->player.y = MAP_HEIGHT / 2;

    // Generate a random number of rooms
    int num_rooms = rand() % 10 + 5;

    // Generate each room
    for (int i = 0; i < num_rooms; i++) {
        // Get the room's width and height
        int room_width = rand() % 10 + 5;
        int room_height = rand() % 10 + 5;

        // Get the room's position
        int room_x = rand() % (MAP_WIDTH - room_width);
        int room_y = rand() % (MAP_HEIGHT - room_height);

        // Place the room on the map
        for (int j = room_x; j < room_x + room_width; j++) {
            for (int k = room_y; k < room_y + room_height; k++) {
                level->map[j][k] = '*';
            }
        }
    }
}

// Function to print a level
void print_level(level_t *level) {
    // Print the map
    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            printf("%c", level->map[i][j]);
        }
        printf("\n");
    }

    // Print the player's position
    printf("Player: (%d, %d)\n", level->player.x, level->player.y);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new level
    level_t level;

    // Generate the level
    generate_level(&level);

    // Print the level
    print_level(&level);

    return 0;
}