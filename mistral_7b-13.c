//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 10
#define DEPTH 5

typedef struct {
    int x, y, z;
    int is_wall;
} Cell;

void generate_dungeon(Cell dungeon[WIDTH][HEIGHT][DEPTH]) {
    srand(time(NULL));
    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 0; y < HEIGHT; ++y) {
            for (int z = 0; z < DEPTH; ++z) {
                dungeon[x][y][z].x = x;
                dungeon[x][y][z].y = y;
                dungeon[x][y][z].z = z;
                if (x < WIDTH / 2 || x > WIDTH - (WIDTH / 2) || y < HEIGHT / 2 || y > HEIGHT - (HEIGHT / 2)) {
                    dungeon[x][y][z].is_wall = 1;
                } else {
                    dungeon[x][y][z].is_wall = rand() % 2;
                }
            }
        }
    }
}

void print_dungeon(Cell dungeon[WIDTH][HEIGHT][DEPTH]) {
    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 0; y < HEIGHT; ++y) {
            for (int z = 0; z < DEPTH; ++z) {
                if (dungeon[x][y][z].is_wall) {
                    printf("#");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }
    }
}

int main() {
    Cell dungeon[WIDTH][HEIGHT][DEPTH];
    generate_dungeon(dungeon);
    print_dungeon(dungeon);
    return 0;
}