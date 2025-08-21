//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 5000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i-1][j] == 1) {
                    grid[i-1][j] = -1;
                }
                if (i < HEIGHT-1 && grid[i+1][j] == 1) {
                    grid[i+1][j] = -1;
                }
                if (j > 0 && grid[i][j-1] == 1) {
                    grid[i][j-1] = -1;
                }
                if (j < WIDTH-1 && grid[i][j+1] == 1) {
                    grid[i][j+1] = -1;
                }
            }
        }
    }
}

void display() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 1) {
                printf("X");
            } else if (grid[i][j] == -1) {
                printf("-");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init();

    for (int i = 0; i < DROPS; ++i) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (y == 0 || y == HEIGHT-1) {
            continue;
        }

        if (grid[y-1][x] == 1) {
            continue;
        }

        grid[y][x] = 1;
        count++;

        if (count >= THRESHOLD) {
            percolate();
            count = 0;
        }
    }

    display();

    return 0;
}