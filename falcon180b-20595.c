//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 200
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) count++;
    if (x < HEIGHT - 1 && grid[x + 1][y] == 1) count++;
    if (y > 0 && grid[x][y - 1] == 1) count++;
    if (y < WIDTH - 1 && grid[x][y + 1] == 1) count++;
    return count;
}

void percolate(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) return;
    if (grid[x][y]!= 1) return;
    grid[x][y] = 2;
    if (count_neighbors(x, y) < THRESHOLD) return;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[x + i][y + j] == 1) {
                percolate(x + i, y + j);
            }
        }
    }
}

int main() {
    init();
    print_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            percolate(x, y);
        }
    }
    print_grid();
    return 0;
}