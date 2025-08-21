//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25
#define NUM_ROOMS 10

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    char symbol;
    char color;
} entity;

typedef struct {
    point p1, p2;
} rect;

void init_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            map[i][j] = '#';
        }
    }
}

void generate_room(char map[MAP_HEIGHT][MAP_WIDTH], rect room) {
    for (int i = room.p1.y; i <= room.p2.y; i++) {
        for (int j = room.p1.x; j <= room.p2.x; j++) {
            map[i][j] = '.';
        }
    }
}

void generate_rooms(char map[MAP_HEIGHT][MAP_WIDTH], int num_rooms) {
    srand(time(NULL));

    for (int i = 0; i < num_rooms; i++) {
        rect room;

        room.p1.x = rand() % (MAP_WIDTH - 4) + 2;
        room.p1.y = rand() % (MAP_HEIGHT - 4) + 2;
        room.p2.x = room.p1.x + rand() % 4 + 2;
        room.p2.y = room.p1.y + rand() % 4 + 2;

        generate_room(map, room);
    }
}

void generate_corridor(char map[MAP_HEIGHT][MAP_WIDTH], point p1, point p2) {
    if (p1.x == p2.x) {
        for (int i = p1.y; i <= p2.y; i++) {
            map[i][p1.x] = '.';
        }
    } else {
        for (int i = p1.x; i <= p2.x; i++) {
            map[p1.y][i] = '.';
        }
    }
}

void generate_corridors(char map[MAP_HEIGHT][MAP_WIDTH], int num_rooms) {
    srand(time(NULL));

    for (int i = 0; i < num_rooms - 1; i++) {
        point p1, p2;

        p1.x = rand() % MAP_WIDTH;
        p1.y = rand() % MAP_HEIGHT;

        p2.x = rand() % MAP_WIDTH;
        p2.y = rand() % MAP_HEIGHT;

        generate_corridor(map, p1, p2);
    }
}

void print_map(char map[MAP_HEIGHT][MAP_WIDTH]) {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char map[MAP_HEIGHT][MAP_WIDTH];

    init_map(map);
    generate_rooms(map, NUM_ROOMS);
    generate_corridors(map, NUM_ROOMS);

    print_map(map);

    return 0;
}