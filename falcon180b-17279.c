//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 4

int grid[HEIGHT][WIDTH];
int num_drops = 0;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void draw_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, dx, dy;
    for (int k = 0; k < num_drops; k++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        dx = 0;
        dy = 0;
        while (dx == 0 && dy == 0) {
            int r = rand() % 2;
            if (r == 0) {
                dx = 1;
            } else {
                dy = 1;
            }
        }
        while (grid[x][y] == 0 && (x + dx < HEIGHT) && (y + dy < WIDTH)) {
            grid[x][y] = 1;
            x += dx;
            y += dy;
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            num_drops++;
        }
    }
    draw_grid();
    printf("Number of drops: %d\n", num_drops);
    percolate();
    draw_grid();
    return 0;
}