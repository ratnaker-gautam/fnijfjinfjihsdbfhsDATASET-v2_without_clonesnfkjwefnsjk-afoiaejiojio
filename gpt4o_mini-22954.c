//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WIDTH 20
#define MAX_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int width, height;
} Room;

char dungeon[MAX_HEIGHT][MAX_WIDTH];

void initialize_dungeon() {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            dungeon[y][x] = '#'; // Wall
        }
    }
}

bool room_fits(Room room) {
    for (int y = room.position.y; y < room.position.y + room.height; y++) {
        for (int x = room.position.x; x < room.position.x + room.width; x++) {
            if (dungeon[y][x] != '#') return false;
        }
    }
    return true;
}

void place_room(Room room) {
    for (int y = room.position.y; y < room.position.y + room.height; y++) {
        for (int x = room.position.x; x < room.position.x + room.width; x++) {
            dungeon[y][x] = '.'; // Floor
        }
    }
}

Room create_random_room() {
    Room room;
    room.width = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
    room.height = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
    room.position.x = rand() % (MAX_WIDTH - room.width - 1);
    room.position.y = rand() % (MAX_HEIGHT - room.height - 1);
    return room;
}

void generate_dungeon() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room new_room = create_random_room();
        if (room_fits(new_room)) {
            place_room(new_room);
        }
    }
}

void print_dungeon() {
    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    generate_dungeon();
    print_dungeon();
    
    return 0;
}