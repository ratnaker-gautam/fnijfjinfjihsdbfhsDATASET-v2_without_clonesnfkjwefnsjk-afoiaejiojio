//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int drops = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int countAdj(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) count++;
    if (x < HEIGHT - 1 && grid[x + 1][y] == 1) count++;
    if (y > 0 && grid[x][y - 1] == 1) count++;
    if (y < WIDTH - 1 && grid[x][y + 1] == 1) count++;
    return count;
}

void percolate() {
    int x = rand() % HEIGHT;
    int y = rand() % WIDTH;
    if (grid[x][y] == 0 && countAdj(x, y) == THRESHOLD) {
        grid[x][y] = 1;
        drops++;
    }
}

int main() {
    init();
    printf("Percolation Simulation\n");
    draw();
    for (int i = 0; i < DROPS; i++) {
        percolate();
        draw();
        printf("\rDrops: %d", drops);
        fflush(stdout);
    }
    printf("\nSimulation Complete.");
    return 0;
}