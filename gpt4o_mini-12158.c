//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define NUMBER_OF_ROOMS 5
#define ROOM_MAX_SIZE 6
#define ROOM_MIN_SIZE 3

typedef struct {
    int x, y;
    int width, height;
} Room;

typedef struct {
    char map[MAP_HEIGHT][MAP_WIDTH];
} Dungeon;

void initializeDungeon(Dungeon *dungeon) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            dungeon->map[y][x] = '#'; // Wall
        }
    }
}

void createRoom(Dungeon *dungeon, Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            dungeon->map[y][x] = '.'; // Floor
        }
    }
}

int roomFits(Dungeon *dungeon, Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            if (dungeon->map[y][x] != '#') {
                return 0; // Room does not fit
            }
        }
    }
    return 1; // Room fits
}

void placeRoom(Dungeon *dungeon) {
    Room room;
    room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room.x = rand() % (MAP_WIDTH - room.width - 1) + 1;
    room.y = rand() % (MAP_HEIGHT - room.height - 1) + 1;

    if (roomFits(dungeon, room)) {
        createRoom(dungeon, room);
    }
}

void generateDungeon(Dungeon *dungeon) {
    for (int i = 0; i < NUMBER_OF_ROOMS; i++) {
        placeRoom(dungeon);
    }
}

void printDungeon(Dungeon *dungeon) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            putchar(dungeon->map[y][x]);
        }
        putchar('\n');
    }
}

void initGame() {
    srand(time(NULL));
}

int main() {
    initGame();
    Dungeon dungeon;
    initializeDungeon(&dungeon);
    generateDungeon(&dungeon);
    printDungeon(&dungeon);
    return 0;
}