//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50
#define MAX_ROOMS 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

typedef struct {
    Point position;
    Tile tile;
} Cell;

typedef struct {
    Cell cells[HEIGHT][WIDTH];
} Map;

void generate_map(Map *map) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            map->cells[i][j].tile.symbol = '.';
            map->cells[i][j].tile.color = 7;
        }
    }
}

void generate_room(Map *map, int x, int y, int w, int h) {
    int i, j;
    for (i = x; i < x + w; i++) {
        for (j = y; j < y + h; j++) {
            map->cells[j][i].tile.symbol = '#';
            map->cells[j][i].tile.color = 1;
        }
    }
}

void generate_dungeon(Map *map) {
    int i, j, k;
    for (i = 0; i < MAX_ROOMS; i++) {
        k = rand() % (HEIGHT - 5) + 2;
        j = rand() % (WIDTH - 5) + 2;
        generate_room(map, j, k, rand() % 7 + 3, rand() % 7 + 3);
    }
}

void print_map(Map *map) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", map->cells[i][j].tile.symbol);
        }
        printf("\n");
    }
}

int main() {
    Map map;
    generate_map(&map);
    generate_dungeon(&map);
    print_map(&map);
    return 0;
}