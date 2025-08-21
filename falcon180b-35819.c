//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3
#define EMPTY '.'
#define FULL '*'
#define DROP 'd'

char grid[HEIGHT][WIDTH];
int top, bottom;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
    top = HEIGHT - 1;
    bottom = 0;
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == FULL) count++;
    if (x < WIDTH-1 && grid[x+1][y] == FULL) count++;
    if (y > 0 && grid[x][y-1] == FULL) count++;
    if (y < HEIGHT-1 && grid[x][y+1] == FULL) count++;
    return count;
}

void percolate(int x, int y) {
    if (y > bottom) bottom = y;
    if (y < top) top = y;
    grid[y][x] = FULL;
}

void drop() {
    int x = rand() % WIDTH;
    int y = HEIGHT - 1;
    while (y > bottom && grid[y][x]!= EMPTY) y--;
    percolate(x, y);
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        drop();
        draw();
        usleep(100000);
    }
    printf("\n");
    return 0;
}