//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define ROOM_MAX_SIZE 5
#define ROOM_MIN_SIZE 3
#define MAX_ROOMS 10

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
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            map[y][x] = '#'; // Wall
        }
    }
}

int create_room(int x, int y, int width, int height) {
    // Check if the room can fit
    for(int i = x; i < x + width; i++) {
        for(int j = y; j < y + height; j++) {
            if(i >= MAP_WIDTH || j >= MAP_HEIGHT || map[j][i] != '#') {
                return 0;
            }
        }
    }

    // Place the room
    for(int i = x; i < x + width; i++) {
        for(int j = y; j < y + height; j++) {
            map[j][i] = '.'; // Floor
        }
    }
    return 1;
}

void place_rooms() {
    for(int r = 0; r < MAX_ROOMS; r++) {
        int width = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        int height = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        int x = rand() % (MAP_WIDTH - width - 1) + 1;
        int y = rand() % (MAP_HEIGHT - height - 1) + 1;

        if(create_room(x, y, width, height)) {
            rooms[num_rooms] = (Room){x, y, width, height};
            num_rooms++;
        }
    }
}

void connect_rooms(Room r1, Room r2) {
    int center1_x = r1.x + r1.width / 2;
    int center1_y = r1.y + r1.height / 2;
    int center2_x = r2.x + r2.width / 2;
    int center2_y = r2.y + r2.height / 2;

    if(rand() % 2) {
        for(int x = center1_x; x != center2_x; x += (center2_x > center1_x ? 1 : -1)) {
            map[center1_y][x] = '.'; // Create horizontal corridor
        }
        for(int y = center1_y; y != center2_y; y += (center2_y > center1_y ? 1 : -1)) {
            map[y][center2_x] = '.'; // Create vertical corridor
        }
    } else {
        for(int y = center1_y; y != center2_y; y += (center2_y > center1_y ? 1 : -1)) {
            map[y][center1_x] = '.'; // Create vertical corridor
        }
        for(int x = center1_x; x != center2_x; x += (center2_x > center1_x ? 1 : -1)) {
            map[center2_y][x] = '.'; // Create horizontal corridor
        }
    }
}

void connect_all_rooms() {
    for(int i = 0; i < num_rooms - 1; i++) {
        connect_rooms(rooms[i], rooms[i + 1]);
    }
}

void display_map() {
    for(int y = 0; y < MAP_HEIGHT; y++) {
        for(int x = 0; x < MAP_WIDTH; x++) {
            putchar(map[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL));
    initialize_map();
    place_rooms();
    connect_all_rooms();
    display_map();

    return 0;
}