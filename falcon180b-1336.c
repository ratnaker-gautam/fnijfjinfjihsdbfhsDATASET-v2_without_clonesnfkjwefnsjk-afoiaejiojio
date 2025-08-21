//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define P 0.5
#define N 100

int grid[HEIGHT][WIDTH];
int num_droplets = 0;
int num_percolations = 0;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_droplet(int x, int y) {
    grid[y][x] = 1;
    num_droplets++;
}

void percolate() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int count = 0;

    while (y < HEIGHT - 1 && grid[y][x] == 1) {
        y++;
        count++;
    }

    if (count == 0) {
        return;
    }

    if (y == HEIGHT - 1) {
        num_percolations++;
    }

    grid[y][x] = 0;
}

int main() {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < N; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (y == 0 || y == HEIGHT - 1) {
            continue;
        }

        if (x == 0 || x == WIDTH - 1) {
            continue;
        }

        add_droplet(x, y);
    }

    for (int i = 0; i < N * 10; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (y == 0 || y == HEIGHT - 1) {
            continue;
        }

        if (x == 0 || x == WIDTH - 1) {
            continue;
        }

        percolate();
    }

    printf("Num droplets: %d\n", num_droplets);
    printf("Num percolations: %d\n", num_percolations);

    return 0;
}