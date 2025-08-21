//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 10

typedef struct {
    int x, y;
    int width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];

void initialize_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; ++y) {
        for (int x = 0; x < DUNGEON_WIDTH; ++x) {
            dungeon[y][x] = '#'; // Walls
        }
    }
}

void create_room(Room room) {
    for (int y = room.y; y < room.y + room.height; ++y) {
        for (int x = room.x; x < room.x + room.width; ++x) {
            dungeon[y][x] = '.'; // Floor
        }
    }
}

Room generate_room() {
    Room room;
    room.width = rand() % 3 + 3;  // Random width between 3 and 5
    room.height = rand() % 3 + 3; // Random height between 3 and 5
    room.x = rand() % (DUNGEON_WIDTH - room.width - 1) + 1;
    room.y = rand() % (DUNGEON_HEIGHT - room.height - 1) + 1;
    return room;
}

void generate_dungeon() {
    for (int i = 0; i < MAX_ROOMS; ++i) {
        Room room = generate_room();
        create_room(room);
    }
}

void print_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; ++y) {
        for (int x = 0; x < DUNGEON_WIDTH; ++x) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initialize_dungeon();
    generate_dungeon();
    print_dungeon();

    printf("Use W/A/S/D to navigate the dungeon (not implemented)\n");
    return 0;
}