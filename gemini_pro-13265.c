//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_MAP_WIDTH 80
#define MAX_MAP_HEIGHT 25
#define MAX_ROOMS 10

typedef struct room {
    int x, y, w, h;
} room_t;

typedef struct map {
    char tiles[MAX_MAP_HEIGHT][MAX_MAP_WIDTH];
    room_t rooms[MAX_ROOMS];
    int num_rooms;
} map_t;

void init_map(map_t *map) {
    for (int i = 0; i < MAX_MAP_HEIGHT; i++) {
        for (int j = 0; j < MAX_MAP_WIDTH; j++) {
            map->tiles[i][j] = '#';
        }
    }

    map->num_rooms = 0;
}

void generate_room(map_t *map, int x, int y, int w, int h) {
    for (int i = y; i < y + h; i++) {
        for (int j = x; j < x + w; j++) {
            map->tiles[i][j] = '.';
        }
    }

    map->rooms[map->num_rooms].x = x;
    map->rooms[map->num_rooms].y = y;
    map->rooms[map->num_rooms].w = w;
    map->rooms[map->num_rooms].h = h;

    map->num_rooms++;
}

void generate_map(map_t *map) {
    srand(time(NULL));

    int num_rooms = rand() % MAX_ROOMS + 1;

    for (int i = 0; i < num_rooms; i++) {
        int x = rand() % MAX_MAP_WIDTH - 10;
        int y = rand() % MAX_MAP_HEIGHT - 10;
        int w = rand() % 10 + 5;
        int h = rand() % 10 + 5;

        generate_room(map, x, y, w, h);
    }
}

void print_map(map_t *map) {
    for (int i = 0; i < MAX_MAP_HEIGHT; i++) {
        for (int j = 0; j < MAX_MAP_WIDTH; j++) {
            printf("%c", map->tiles[i][j]);
        }
        printf("\n");
    }
}

int main() {
    map_t map;
    init_map(&map);
    generate_map(&map);
    print_map(&map);

    return 0;
}