//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 10
#define ROOM_MAX_SIZE 6
#define ROOM_MIN_SIZE 4

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];
Room rooms[MAX_ROOMS];
int num_rooms = 0;

void initialize_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '#'; // Fill map with walls
        }
    }
}

int can_place_room(int room_x, int room_y, int room_width, int room_height) {
    for (int y = room_y; y < room_y + room_height; y++) {
        for (int x = room_x; x < room_x + room_width; x++) {
            if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT || map[y][x] != '#') {
                return 0; // Out of bounds or overlap
            }
        }
    }
    return 1; // Can place the room
}

void place_room(int room_x, int room_y, int room_width, int room_height) {
    for (int y = room_y; y < room_y + room_height; y++) {
        for (int x = room_x; x < room_x + room_width; x++) {
            map[y][x] = '.'; // Fill map with floors
        }
    }
}

void create_room() {
    int room_width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int room_height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int room_x = rand() % (MAP_WIDTH - room_width - 1) + 1;
    int room_y = rand() % (MAP_HEIGHT - room_height - 1) + 1;

    if (can_place_room(room_x, room_y, room_width, room_height)) {
        place_room(room_x, room_y, room_width, room_height);
        rooms[num_rooms++] = (Room){room_x, room_y, room_width, room_height};
    }
}

void recursive_room_generation(int rooms_to_create) {
    if (rooms_to_create <= 0 || num_rooms >= MAX_ROOMS) {
        return; // Base case
    }
    
    create_room(); // Try to create a room
    recursive_room_generation(rooms_to_create - 1); // Recursive call
}

void print_map() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initialize_map();
    recursive_room_generation(20); // Try to create up to 20 rooms
    print_map(); // Display the generated map
    return 0;
}