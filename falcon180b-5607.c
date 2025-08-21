//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int drops;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    drops = 0;
}

void draw() {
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

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) count++;
    if (x < HEIGHT - 1 && grid[x + 1][y] == 1) count++;
    if (y > 0 && grid[x][y - 1] == 1) count++;
    if (y < WIDTH - 1 && grid[x][y + 1] == 1) count++;
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                int neighbors = count_neighbors(i, j);
                if (neighbors < THRESHOLD) {
                    grid[i][j] = 0;
                }
            } else if (grid[i][j] == 0) {
                if (drops < DROPS) {
                    x = rand() % HEIGHT;
                    y = rand() % WIDTH;
                    if (grid[x][y] == 1) {
                        grid[i][j] = 1;
                        drops++;
                    }
                }
            }
        }
    }
}

int main() {
    init();
    while (drops < DROPS) {
        draw();
        percolate();
    }
    return 0;
}