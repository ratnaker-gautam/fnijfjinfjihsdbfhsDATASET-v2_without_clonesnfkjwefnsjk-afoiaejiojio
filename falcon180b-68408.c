//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;
int top = 0;
int bottom = HEIGHT - 1;
int left = 0;
int right = WIDTH - 1;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    grid[0][0] = 1;
    grid[0][1] = 1;
    grid[0][2] = 1;
    grid[HEIGHT - 1][WIDTH - 1] = 1;
    grid[HEIGHT - 1][WIDTH - 2] = 1;
    grid[HEIGHT - 1][WIDTH - 3] = 1;
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check(int x, int y) {
    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
        return 1;
    }
    return 0;
}

void percolate() {
    int x = rand() % HEIGHT;
    int y = rand() % WIDTH;

    if (grid[x][y] == 1) {
        grid[x][y] = 0;
        count++;
    }
}

int main() {
    init();
    int x, y;

    while (count < DROPS) {
        percolate();
        draw();

        printf("Press enter to continue...");
        getchar();
    }

    printf("Simulation complete!\n");
    printf("Total drops: %d\n", count);

    return 0;
}