//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: all-encompassing
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 23
#define MAX_ROOMS 10
#define MIN_ROOM_SIZE 6
#define MAX_ROOM_SIZE 10

typedef struct Room {
    int x1, y1, x2, y2;
} Room;

typedef struct Map {
    char tiles[MAP_WIDTH][MAP_HEIGHT];
    Room rooms[MAX_ROOMS];
    int num_rooms;
} Map;

void generate_map(Map *map) {
    srand(time(NULL));

    // Initialize the map with empty tiles
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map->tiles[x][y] = ' ';
        }
    }

    // Generate rooms
    map->num_rooms = rand() % MAX_ROOMS + 1;
    for (int i = 0; i < map->num_rooms; i++) {
        int x1 = rand() % (MAP_WIDTH - MIN_ROOM_SIZE - 1) + 1;
        int y1 = rand() % (MAP_HEIGHT - MIN_ROOM_SIZE - 1) + 1;
        int x2 = x1 + rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE) + MIN_ROOM_SIZE;
        int y2 = y1 + rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE) + MIN_ROOM_SIZE;

        map->rooms[i] = (Room) {x1, y1, x2, y2};

        // Draw the room
        for (int y = y1; y < y2; y++) {
            for (int x = x1; x < x2; x++) {
                map->tiles[x][y] = '.';
            }
        }
    }

    // Connect the rooms with corridors
    for (int i = 0; i < map->num_rooms - 1; i++) {
        Room *room1 = &map->rooms[i];
        Room *room2 = &map->rooms[i + 1];

        int x1 = room1->x2;
        int y1 = room1->y1 + rand() % (room1->y2 - room1->y1);
        int x2 = room2->x1;
        int y2 = room2->y1 + rand() % (room2->y2 - room2->y1);

        // Draw the corridor
        for (int x = x1; x != x2; x += (x2 - x1) / abs(x2 - x1)) {
            map->tiles[x][y1] = '#';
        }
        for (int y = y1; y != y2; y += (y2 - y1) / abs(y2 - y1)) {
            map->tiles[x2][y] = '#';
        }
    }

    // Add some walls
    for (int y = 0; y < MAP_HEIGHT; y++) {
        map->tiles[0][y] = '#';
        map->tiles[MAP_WIDTH - 1][y] = '#';
    }
    for (int x = 0; x < MAP_WIDTH; x++) {
        map->tiles[x][0] = '#';
        map->tiles[x][MAP_HEIGHT - 1] = '#';
    }
}

void print_map(Map *map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map->tiles[x][y]);
        }
        printf("\n");
    }
}

int main() {
    Map map;
    generate_map(&map);
    print_map(&map);

    return 0;
}