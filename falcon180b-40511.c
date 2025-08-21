//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Tile;

Tile wall = {'#', 0};
Tile floor = {'.', 0};
Tile door = {'+', 0};
Tile player = {'@', 0};

void init_map(Tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = wall;
        }
    }
}

void print_map(Tile map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

int in_bounds(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void generate_room(Tile map[HEIGHT][WIDTH], Point start, int size) {
    int max_x = start.x + size - 1;
    int min_x = start.x;
    int max_y = start.y + size - 1;
    int min_y = start.y;

    for (int i = min_x; i <= max_x; i++) {
        for (int j = min_y; j <= max_y; j++) {
            if (in_bounds(i, j)) {
                map[j][i] = floor;
            }
        }
    }
}

void generate_dungeon(Tile map[HEIGHT][WIDTH]) {
    srand(time(NULL));

    Point start = {0, 0};
    int num_rooms = rand() % MAX_ROOMS + 3;

    for (int i = 0; i < num_rooms; i++) {
        int size = rand() % 5 + 3;
        generate_room(map, start, size);
        start.x += size;
        if (start.x >= WIDTH) {
            start.x = 0;
            start.y += size;
        }
    }
}

int main() {
    Tile map[HEIGHT][WIDTH];
    init_map(map);
    generate_dungeon(map);

    while (1) {
        system("clear");
        print_map(map);
        printf("Press any key to continue...\n");
        getchar();
    }

    return 0;
}