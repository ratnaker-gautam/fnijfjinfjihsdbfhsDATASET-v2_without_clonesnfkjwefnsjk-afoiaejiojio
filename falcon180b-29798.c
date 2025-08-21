//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

void init_map(Tile map[20][40], int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            map[i][j].symbol = '#';
            map[i][j].color = 0;
        }
    }
}

void generate_dungeon(Tile map[20][40], int width, int height) {
    int start_x = rand() % width + 1;
    int start_y = rand() % height + 1;
    map[start_x][start_y].symbol = '@';
    map[start_x][start_y].color = 1;

    Point path[100];
    path[0].x = start_x;
    path[0].y = start_y;

    int path_length = 0;

    while (path_length < 100) {
        int next_x = rand() % width + 1;
        int next_y = rand() % height + 1;

        while (next_x == path[path_length - 1].x && next_y == path[path_length - 1].y) {
            next_x = rand() % width + 1;
            next_y = rand() % height + 1;
        }

        if (map[next_x][next_y].symbol == '#') {
            map[next_x][next_y].symbol = '.';
            map[next_x][next_y].color = 0;
        }

        path[path_length].x = next_x;
        path[path_length].y = next_y;
        path_length++;
    }
}

void print_map(Tile map[20][40], int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (map[i][j].color == 0) {
                printf(" ");
            } else {
                printf("%c", map[i][j].symbol);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Tile map[20][40];
    init_map(map, 20, 40);
    generate_dungeon(map, 20, 40);

    print_map(map, 20, 40);

    return 0;
}