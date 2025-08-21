//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Room types
#define ROOM_EMPTY 0
#define ROOM_DOOR 1
#define ROOM_MONSTER 2
#define ROOM_TREASURE 3

// Room struct
typedef struct Room {
    int type; // type of room
    int north; // north door
    int east; // east door
    int south; // south door
    int west; // west door
} Room;

// Map size
#define MAP_WIDTH 10
#define MAP_HEIGHT 10

// Map array
Room map[MAP_WIDTH][MAP_HEIGHT];

// Player position
int player_x = 0;
int player_y = 0;

// Function to generate a random map
void generate_map() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the map
    for (int x = 0; x < MAP_WIDTH; x++) {
        for (int y = 0; y < MAP_HEIGHT; y++) {
            // Generate a random room type
            map[x][y].type = rand() % 4;

            // Generate random doors
            map[x][y].north = rand() % 2;
            map[x][y].east = rand() % 2;
            map[x][y].south = rand() % 2;
            map[x][y].west = rand() % 2;
        }
    }

    // Add a door to the starting room
    map[0][0].north = 1;

    // Add a door to the exit room
    map[MAP_WIDTH - 1][MAP_HEIGHT - 1].south = 1;
}

// Function to print the map
void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            switch (map[x][y].type) {
                case ROOM_EMPTY:
                    printf(" ");
                    break;
                case ROOM_DOOR:
                    printf("+");
                    break;
                case ROOM_MONSTER:
                    printf("M");
                    break;
                case ROOM_TREASURE:
                    printf("$");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to move the player
int move_player(int direction) {
    switch (direction) {
        case 'n':
            if (map[player_x][player_y].north) {
                player_y--;
                return 1;
            }
            break;
        case 'e':
            if (map[player_x][player_y].east) {
                player_x++;
                return 1;
            }
            break;
        case 's':
            if (map[player_x][player_y].south) {
                player_y++;
                return 1;
            }
            break;
        case 'w':
            if (map[player_x][player_y].west) {
                player_x--;
                return 1;
            }
            break;
    }

    return 0;
}

// Function to check if the player is in a room with a monster
int is_player_in_monster_room() {
    return map[player_x][player_y].type == ROOM_MONSTER;
}

// Function to check if the player is in a room with a treasure
int is_player_in_treasure_room() {
    return map[player_x][player_y].type == ROOM_TREASURE;
}

// Main function
int main() {
    // Generate the map
    generate_map();

    // Print the map
    print_map();

    // Main game loop
    while (1) {
        // Get the player's input
        char input = getchar();

        // Move the player
        if (move_player(input)) {
            // Print the map
            print_map();

            // Check if the player is in a room with a monster
            if (is_player_in_monster_room()) {
                printf("You died!\n");
                break;
            }

            // Check if the player is in a room with a treasure
            if (is_player_in_treasure_room()) {
                printf("You found the treasure!\n");
                break;
            }
        }
    }

    return 0;
}