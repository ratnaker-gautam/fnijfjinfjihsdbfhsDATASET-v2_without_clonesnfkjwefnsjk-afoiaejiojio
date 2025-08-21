//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

typedef struct {
    int x, y;
} Point;

void init(int grid[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

int count_neighbors(int grid[HEIGHT][WIDTH], Point p) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(p.y + i + HEIGHT) % HEIGHT][(p.x + j + WIDTH) % WIDTH]) {
                count++;
            }
        }
    }
    return count;
}

void percolate(int grid[HEIGHT][WIDTH]) {
    for (int k = 0; k < DROPS; k++) {
        Point p = { rand() % HEIGHT, rand() % WIDTH };
        if (grid[p.y][p.x] == 0 && count_neighbors(grid, p) >= THRESHOLD) {
            grid[p.y][p.x] = 1;
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    int grid[HEIGHT][WIDTH];
    init(grid);
    percolate(grid);
    print_grid(grid);
    return 0;
}