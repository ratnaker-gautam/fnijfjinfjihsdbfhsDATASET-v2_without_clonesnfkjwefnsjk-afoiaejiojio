//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 15
#define DEPTH 5

typedef struct {
    int x, y, z;
} point;

int map[WIDTH][HEIGHT][DEPTH];

void init_map() {
    srand(time(NULL));
    for (int z = 0; z < DEPTH; ++z) {
        for (int y = 0; y < HEIGHT; ++y) {
            for (int x = 0; x < WIDTH; ++x) {
                map[x][y][z] = rand() % 3;
            }
        }
    }
}

point find_nearest_empty_cell(point start) {
    point best = start;
    int best_dist = 0;

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dz = -1; dz <= 1; ++dz) {
                if (dx == 0 && dy == 0 && dz == 0) continue;

                int xx = start.x + dx, yy = start.y + dy, zz = start.z + dz;
                if (xx < 0 || xx >= WIDTH || yy < 0 || yy >= HEIGHT || zz < 0 || zz >= DEPTH) continue;
                if (map[xx][yy][zz] != 0) continue;

                int dist = (dx * dx) + (dy * dy) + (dz * dz);
                if (dist < best_dist || (dist == best_dist && rand() % 2)) {
                    best = (point){xx, yy, zz};
                    best_dist = dist;
                }
            }
        }
    }

    return best;
}

int main() {
    point player = {12, 7, 0};
    init_map();

    while (1) {
        point next = find_nearest_empty_cell(player);
        if (next.x == player.x && next.y == player.y && next.z == player.z) {
            printf("You reached the end! Congratulations!\n");
            break;
        }

        printf("Moving to (%d, %d, %d)\n", next.x, next.y, next.z);
        player = next;
    }

    return 0;
}