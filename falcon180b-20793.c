//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000

int grid[HEIGHT][WIDTH];
int drops = 0;
int top = 0;
int bottom = HEIGHT - 1;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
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

void percolate() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    if (grid[y][x] == 0 && y > 0 && grid[y - 1][x] == 1) {
        grid[y][x] = 1;
        grid[y - 1][x] = 0;
        drops++;
    }
}

void simulate() {
    init();

    while (drops < DROPS) {
        percolate();
        draw();
    }

    printf("\nSimulation complete.\n");
    printf("Total drops: %d\n", drops);
}

int main() {
    simulate();
    return 0;
}