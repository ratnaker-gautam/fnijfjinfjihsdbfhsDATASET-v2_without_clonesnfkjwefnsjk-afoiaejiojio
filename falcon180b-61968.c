//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point top_left;
    int width, height;
} Rectangle;

typedef struct {
    char symbol;
    int color;
} Cell;

typedef struct {
    Cell cells[MAP_WIDTH][MAP_HEIGHT];
} Map;

void generate_map(Map *map) {
    int i, j;
    for (i = 0; i < MAP_WIDTH; i++) {
        for (j = 0; j < MAP_HEIGHT; j++) {
            map->cells[i][j].symbol = '.';
            map->cells[i][j].color = 0;
        }
    }
}

void draw_map(Map *map) {
    int i, j;
    for (i = 0; i < MAP_WIDTH; i++) {
        for (j = 0; j < MAP_HEIGHT; j++) {
            printf("%c", map->cells[i][j].symbol);
        }
        printf("\n");
    }
}

void generate_room(Map *map, Rectangle *room) {
    int i, j;
    for (i = room->top_left.x; i < room->top_left.x + room->width; i++) {
        for (j = room->top_left.y; j < room->top_left.y + room->height; j++) {
            map->cells[i][j].symbol = '#';
            map->cells[i][j].color = 1;
        }
    }
}

void generate_rooms(Map *map, int num_rooms) {
    int i;
    Rectangle rooms[MAX_ROOMS];
    for (i = 0; i < num_rooms; i++) {
        rooms[i].top_left.x = rand() % MAP_WIDTH;
        rooms[i].top_left.y = rand() % MAP_HEIGHT;
        rooms[i].width = rand() % (MAP_WIDTH - rooms[i].top_left.x) + 1;
        rooms[i].height = rand() % (MAP_HEIGHT - rooms[i].top_left.y) + 1;
        generate_room(map, &rooms[i]);
    }
}

int main() {
    srand(time(NULL));
    Map map;
    generate_map(&map);
    generate_rooms(&map, rand() % MAX_ROOMS + 1);
    draw_map(&map);
    return 0;
}