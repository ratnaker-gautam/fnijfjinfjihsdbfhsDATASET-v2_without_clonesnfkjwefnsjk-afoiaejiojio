//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 10
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 2
#define ROOM_MAX_SIZE 5

typedef struct {
    int x, y;
    int width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Room rooms[MAX_ROOMS];

void initialize_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = '#'; // Fill with walls
        }
    }
}

int create_room(int index, int x, int y, int width, int height) {
    if (x + width >= DUNGEON_WIDTH || y + height >= DUNGEON_HEIGHT) return 0;
    
    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            dungeon[i][j] = '.'; // Empty space inside room
        }
    }

    rooms[index].x = x;
    rooms[index].y = y;
    rooms[index].width = width;
    rooms[index].height = height;
    return 1;
}

void generate_dungeon() {
    srand(time(NULL));
    int room_count = rand() % (MAX_ROOMS) + 1; // Number of rooms

    for (int i = 0; i < room_count; i++) {
        int room_width = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        int room_height = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        int room_x = rand() % (DUNGEON_WIDTH - room_width);
        int room_y = rand() % (DUNGEON_HEIGHT - room_height);

        // Attempt to create a room
        if (create_room(i, room_x, room_y, room_width, room_height)) {
            // Optional: add connections between rooms
            if (i > 0) { // Connect to the previous room
                int prev_x = rooms[i - 1].x + rooms[i - 1].width / 2;
                int prev_y = rooms[i - 1].y + rooms[i - 1].height / 2;
                int current_x = room_x + room_width / 2;
                int current_y = room_y + room_height / 2;
                dungeon[(prev_y + current_y) / 2][(prev_x + current_x) / 2] = '.'; // Create a corridor
            }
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
    initialize_dungeon();
    generate_dungeon();
    print_dungeon();
    return 0;
}