//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAP_WIDTH  80
#define MAP_HEIGHT 40

#define NUM_ROOMS 10
#define MAX_ROOM_WIDTH  8
#define MAX_ROOM_HEIGHT 5

#define NUM_MONSTERS 10

typedef struct {
    int x, y;
} pos_t;

typedef struct {
    pos_t pos;
    int hp;
} mob_t;

typedef struct {
    int x, y, w, h;
} room_t;

void generate_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    int i, j;
    for (i = 0; i < MAP_HEIGHT; i++) {
        for (j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '#';
        }
    }
}

void generate_rooms(char map[MAP_HEIGHT][MAP_WIDTH], room_t *rooms) {
    int i, j, k;
    for (i = 0; i < NUM_ROOMS; i++) {
        rooms[i].w = rand() % MAX_ROOM_WIDTH + 3;
        rooms[i].h = rand() % MAX_ROOM_HEIGHT + 3;
        rooms[i].x = rand() % (MAP_WIDTH - rooms[i].w - 1) + 1;
        rooms[i].y = rand() % (MAP_HEIGHT - rooms[i].h - 1) + 1;
        for (j = rooms[i].y; j < rooms[i].y + rooms[i].h; j++) {
            for (k = rooms[i].x; k < rooms[i].x + rooms[i].w; k++) {
                map[j][k] = '.';
            }
        }
    }
}

void generate_monsters(char map[MAP_HEIGHT][MAP_WIDTH], mob_t *mobs) {
    int i;
    for (i = 0; i < NUM_MONSTERS; i++) {
        mobs[i].pos.x = rand() % MAP_WIDTH;
        mobs[i].pos.y = rand() % MAP_HEIGHT;
        mobs[i].hp = rand() % 10 + 1;
    }
}

void print_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    int i, j;
    for (i = 0; i < MAP_HEIGHT; i++) {
        for (j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char map[MAP_HEIGHT][MAP_WIDTH];
    room_t rooms[NUM_ROOMS];
    mob_t mobs[NUM_MONSTERS];

    generate_map(map);
    generate_rooms(map, rooms);
    generate_monsters(map, mobs);

    print_map(map);

    return 0;
}