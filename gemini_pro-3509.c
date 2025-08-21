//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_ROOMS 10
#define MAX_ROOM_SIZE 10

typedef struct Room {
    int x, y, w, h;
} Room;

typedef struct Level {
    Room rooms[NUM_ROOMS];
    int num_rooms;
} Level;

Level generate_level() {
    Level level;
    level.num_rooms = 0;

    for (int i = 0; i < NUM_ROOMS; i++) {
        Room room;
        room.x = rand() % 100;
        room.y = rand() % 100;
        room.w = rand() % MAX_ROOM_SIZE;
        room.h = rand() % MAX_ROOM_SIZE;

        if (level.num_rooms == 0) {
            level.rooms[level.num_rooms++] = room;
        } else {
            int overlap = 0;
            for (int j = 0; j < level.num_rooms; j++) {
                if (room.x + room.w > level.rooms[j].x &&
                    room.x < level.rooms[j].x + level.rooms[j].w &&
                    room.y + room.h > level.rooms[j].y &&
                    room.y < level.rooms[j].y + level.rooms[j].h) {
                    overlap = 1;
                    break;
                }
            }
            if (!overlap) {
                level.rooms[level.num_rooms++] = room;
            }
        }
    }

    return level;
}

void print_level(Level level) {
    char grid[100][100];
    memset(grid, '.', sizeof(grid));

    for (int i = 0; i < level.num_rooms; i++) {
        Room room = level.rooms[i];
        for (int x = room.x; x < room.x + room.w; x++) {
            for (int y = room.y; y < room.y + room.h; y++) {
                grid[x][y] = '#';
            }
        }
    }

    for (int x = 0; x < 100; x++) {
        for (int y = 0; y < 100; y++) {
            printf("%c", grid[x][y]);
        }
        printf("\n");
    }
}

int main() {
    Level level = generate_level();
    print_level(level);

    return 0;
}