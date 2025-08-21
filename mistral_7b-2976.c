//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 15
#define DEPTH 5

typedef struct {
    int x, y, z;
} cell;

char dungeon[HEIGHT][WIDTH];
cell visited[HEIGHT][WIDTH];

void generate_dungeon(int x, int y, int z) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || z < 0 || z >= DEPTH)
        return;

    visited[y][x].z = z;
    dungeon[y][x] = '.' | (z % 2 == 0 ? '+' : ' ');

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            int nx = x + dx, ny = y + dy;
            if (dx == 0 && dy == 0)
                continue;

            generate_dungeon(nx, ny, z + 1);
        }
    }
}

void print_dungeon() {
    for (int i = 0; i < DEPTH; i++) {
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                cell *c = &visited[y][x];
                printf("%c", dungeon[y][x] | (c->z % 2 == 0 ? '=' : ' '));
            }
            printf("\n");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            visited[y][x].z = -1;

    generate_dungeon(rand() % WIDTH, rand() % HEIGHT, 0);
    print_dungeon();

    return 0;
}