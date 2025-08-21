//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_ROOMS 50

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Cell;

Cell wall = {'#', 0};
Cell floor = {'.', 0};
Cell door = {'+', 0};

void generate_map(Cell map[HEIGHT][WIDTH]) {
    int num_rooms = rand() % MAX_ROOMS + 1;
    Point rooms[MAX_ROOMS];

    for (int i = 0; i < num_rooms; i++) {
        rooms[i].x = rand() % (HEIGHT - 4) + 2;
        rooms[i].y = rand() % (WIDTH - 4) + 2;
    }

    for (int i = 0; i < num_rooms; i++) {
        int x = rooms[i].x;
        int y = rooms[i].y;
        map[y][x] = floor;

        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if (x + j >= 0 && x + j < WIDTH && y + k >= 0 && y + k < HEIGHT) {
                    map[y + k][x + j] = wall;
                }
            }
        }
    }

    for (int i = 0; i < num_rooms; i++) {
        int x = rooms[i].x;
        int y = rooms[i].y;

        if (rand() % 2 == 0) {
            map[y][x - 1] = door;
        } else {
            map[y][x + 1] = door;
        }
    }
}

void print_map(Cell map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j].symbol);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Cell map[HEIGHT][WIDTH];
    generate_map(map);
    print_map(map);

    return 0;
}