//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 40
#define MAP_HEIGHT 20
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 7

typedef struct {
    int x, y;
    int width, height;
} Room;

char map[MAP_HEIGHT][MAP_WIDTH];

// Function to initialize the map
void initializeMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '#'; // Wall
        }
    }
}

// Function to create a room
Room createRoom() {
    Room room;
    room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.x = rand() % (MAP_WIDTH - room.width - 1) + 1;
    room.y = rand() % (MAP_HEIGHT - room.height - 1) + 1;
    return room;
}

// Function to check if the room can be placed
int canPlaceRoom(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            if (map[y][x] != '#') {
                return 0; // Collision with other room
            }
        }
    }
    return 1; // Can place the room
}

// Function to place the room in the map
void placeRoom(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            map[y][x] = '.'; // Floor
        }
    }
}

// Function to generate the dungeon
void generateDungeon() {
    int numRooms = 0;

    while (numRooms < MAX_ROOMS) {
        Room newRoom = createRoom();

        if (canPlaceRoom(newRoom)) {
            placeRoom(newRoom);
            numRooms++;
        }
    }
}

// Function to display the map
void displayMap() {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n'); // New line for next row
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeMap();
    generateDungeon();
    displayMap();
    return 0;
}