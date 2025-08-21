//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define P 0.5
#define N_DROPS 1000

typedef struct {
    int x, y;
} Pos;

void init(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = 0;
        }
    }
}

void draw(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], Pos pos) {
    int count = 0;
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if ((dx!= 0 || dy!= 0) && grid[(pos.y + dy + HEIGHT) % HEIGHT][(pos.x + dx + WIDTH) % WIDTH] == 1) {
                ++count;
            }
        }
    }
    return count;
}

void percolate(int grid[HEIGHT][WIDTH], Pos pos) {
    if (pos.y >= 0 && pos.y < HEIGHT && pos.x >= 0 && pos.x < WIDTH) {
        int neighbors = count_neighbors(grid, pos);
        if (grid[pos.y][pos.x] == 0 && neighbors == 3) {
            grid[pos.y][pos.x] = 1;
        } else if (grid[pos.y][pos.x] == 1 && neighbors!= 2) {
            grid[pos.y][pos.x] = 0;
        }
    }
}

void drop(int grid[HEIGHT][WIDTH], Pos pos) {
    grid[pos.y][pos.x] = 1;
}

int main() {
    srand(time(NULL));

    int grid[HEIGHT][WIDTH];
    init(grid);

    for (int i = 0; i < N_DROPS; ++i) {
        Pos pos = {rand() % HEIGHT, rand() % WIDTH};
        drop(grid, pos);
        percolate(grid, pos);
    }

    draw(grid);

    return 0;
}