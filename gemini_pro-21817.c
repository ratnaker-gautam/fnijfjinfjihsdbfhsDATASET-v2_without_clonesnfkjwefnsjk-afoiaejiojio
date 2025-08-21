//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 24
#define NUM_ROOMS 10

typedef struct Room {
    int x, y, width, height;
} Room;

typedef struct Map {
    char tiles[MAP_WIDTH][MAP_HEIGHT];
    Room rooms[NUM_ROOMS];
} Map;

void generate_map(Map *map) {
    // Initialize the map with empty tiles
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            map->tiles[y][x] = ' ';
        }
    }

    // Generate the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        // Get the room's size and position
        map->rooms[i].width = rand() % 6 + 4;
        map->rooms[i].height = rand() % 6 + 4;
        map->rooms[i].x = rand() % (MAP_WIDTH - map->rooms[i].width);
        map->rooms[i].y = rand() % (MAP_HEIGHT - map->rooms[i].height);

        // Fill the room with tiles
        for (int y = map->rooms[i].y; y < map->rooms[i].y + map->rooms[i].height; y++) {
            for (int x = map->rooms[i].x; x < map->rooms[i].x + map->rooms[i].width; x++) {
                map->tiles[y][x] = '.';
            }
        }
    }

    // Connect the rooms with corridors
    for (int i = 0; i < NUM_ROOMS - 1; i++) {
        // Get the positions of the two rooms
        Room *room1 = &map->rooms[i];
        Room *room2 = &map->rooms[i + 1];

        // Create a corridor between the two rooms
        if (room1->x + room1->width / 2 < room2->x + room2->width / 2) {
            for (int y = room1->y + room1->height / 2; y <= room2->y + room2->height / 2; y++) {
                map->tiles[y][room1->x + room1->width / 2] = '#';
            }
        } else {
            for (int x = room1->x + room1->width / 2; x <= room2->x + room2->width / 2; x++) {
                map->tiles[room1->y + room1->height / 2][x] = '#';
            }
        }
    }
}

void print_map(Map *map) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            printf("%c", map->tiles[y][x]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Map map;
    generate_map(&map);
    print_map(&map);

    return 0;
}