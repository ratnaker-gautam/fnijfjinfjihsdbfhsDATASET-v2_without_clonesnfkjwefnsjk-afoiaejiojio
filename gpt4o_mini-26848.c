//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MAX_SIZE 5
#define ROOM_MIN_SIZE 3

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

char map[HEIGHT][WIDTH];
Room rooms[MAX_ROOMS];

void initialize_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = '#'; // Set map borders
        }
    }
}

void create_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            map[y][x] = '.'; // Set room tiles
        }
    }
}

int room_intersects(Room room) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].width == 0) continue; // Skip empty rooms
        if (room.x < rooms[i].x + rooms[i].width &&
            room.x + room.width > rooms[i].x &&
            room.y < rooms[i].y + rooms[i].height &&
            room.y + room.height > rooms[i].y) {
            return 1; // Rooms intersect
        }
    }
    return 0; // Rooms don't intersect
}

void generate_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room new_room;
        new_room.width = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        new_room.height = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        new_room.x = (rand() % (WIDTH - new_room.width - 1)) + 1;
        new_room.y = (rand() % (HEIGHT - new_room.height - 1)) + 1;

        if (!room_intersects(new_room)) {
            rooms[i] = new_room; // Place new room
            create_room(new_room);
        } else {
            i--; // Retry creating this room
        }
    }
}

void print_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));

    initialize_map();
    generate_rooms();
    print_map();

    return 0;
}