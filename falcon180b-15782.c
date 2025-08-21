//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define W 20
#define H 10
#define N (W*H)
#define D 0.5

typedef struct {
    int x, y;
    int state;
} cell;

cell grid[N];

void init() {
    int i, j;
    srand(time(0));
    for (i = 0; i < N; i++) {
        grid[i].x = rand() % W;
        grid[i].y = rand() % H;
        grid[i].state = rand() % 2;
    }
}

void draw() {
    int i, j;
    for (i = 0; i < W; i++) {
        for (j = 0; j < H; j++) {
            if (grid[(i*H)+j].state == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[(x-1)*H+y].state == 1) count++;
    if (x < W-1 && grid[(x+1)*H+y].state == 1) count++;
    if (y > 0 && grid[x*H+(y-1)].state == 1) count++;
    if (y < H-1 && grid[x*H+(y+1)].state == 1) count++;
    return count;
}

void percolate() {
    int i, j, k;
    for (i = 0; i < N; i++) {
        if (grid[i].state == 0) {
            int neighbors = count_neighbors(grid[i].x, grid[i].y);
            if (neighbors == 3) {
                grid[i].state = 1;
            }
        }
    }
}

int main() {
    init();
    draw();
    percolate();
    draw();
    return 0;
}