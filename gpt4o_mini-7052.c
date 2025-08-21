//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 10

typedef struct {
    int x, y, width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Room rooms[MAX_ROOMS];
int room_count = 0;

void initialize_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = '#'; // Wall
        }
    }
}

int can_place_room(int x, int y, int width, int height) {
    if (x < 1 || y < 1 || x + width >= DUNGEON_WIDTH - 1 || y + height >= DUNGEON_HEIGHT - 1)
        return 0;

    for (int j = y; j < y + height; j++) {
        for (int i = x; i < x + width; i++) {
            if (dungeon[j][i] != '#') {
                return 0; // Space not free
            }
        }
    }
    return 1; // Space is free
}

void place_room(int x, int y, int width, int height) {
    for (int j = y; j < y + height; j++) {
        for (int i = x; i < x + width; i++) {
            dungeon[j][i] = '.'; // Floor
        }
    }
}

void generate_room() {
    int width = rand() % 4 + 3; // Room width 3-6
    int height = rand() % 4 + 3; // Room height 3-6
    int x = rand() % (DUNGEON_WIDTH - width - 1) + 1; 
    int y = rand() % (DUNGEON_HEIGHT - height - 1) + 1; 

    if (can_place_room(x, y, width, height)) {
        place_room(x, y, width, height);
        rooms[room_count++] = (Room){x, y, width, height};
    }
}

void generate_dungeon(int rooms_to_create) {
    if (rooms_to_create <= 0 || room_count >= MAX_ROOMS) return;
    
    generate_room();
    
    generate_dungeon(rooms_to_create - 1);
}

void display_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    generate_dungeon(MAX_ROOMS);
    display_dungeon();
    
    return 0;
}