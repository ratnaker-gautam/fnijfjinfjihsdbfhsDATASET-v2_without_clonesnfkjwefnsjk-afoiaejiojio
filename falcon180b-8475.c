//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 20
#define MAX_MONSTERS 20
#define MAX_ITEMS 20
#define PLAYER_CHAR '@'

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

Tile wall = { '#', 0 };
Tile floor = { '.', 0 };
Tile door = { '+', 0 };
Tile player = { PLAYER_CHAR, 0 };

void draw_map(Tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Tile map[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = wall;
        }
    }

    int player_x = rand() % WIDTH + 1;
    int player_y = rand() % HEIGHT + 1;
    map[player_y][player_x] = floor;

    draw_map(map);

    return 0;
}