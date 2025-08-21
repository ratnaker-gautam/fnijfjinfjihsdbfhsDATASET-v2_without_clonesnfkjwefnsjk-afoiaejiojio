//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define NUM_ROOMS 5
#define ROOM_MAX_SIZE 5
#define ROOM_MIN_SIZE 3

typedef struct {
    int x, y;
    int width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Room rooms[NUM_ROOMS];

void initialize_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '#'; // Fill with walls
        }
    }
}

int create_room(int room_index) {
    int width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    int x = rand() % (DUNGEON_WIDTH - width - 1) + 1;
    int y = rand() % (DUNGEON_HEIGHT - height - 1) + 1;

    rooms[room_index] = (Room){x, y, width, height};

    // Check for collision with existing rooms
    for (int i = 0; i < room_index; i++) {
        if (x < rooms[i].x + rooms[i].width && 
            x + width > rooms[i].x && 
            y < rooms[i].y + rooms[i].height && 
            y + height > rooms[i].y) {
            return 0; // Collision detected
        }
    }

    // Draw the room
    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            dungeon[i][j] = '.';
        }
    }
    return 1; // Success
}

void create_dungeon() {
    for (int i = 0; i < NUM_ROOMS; ) {
        if (create_room(i)) {
            i++;
        }
    }
}

void print_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    initialize_dungeon();
    create_dungeon();
    print_dungeon();

    return 0;
}