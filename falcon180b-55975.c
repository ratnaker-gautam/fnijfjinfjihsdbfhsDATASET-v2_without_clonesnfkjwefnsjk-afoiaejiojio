//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 25
#define WIDTH 50
#define DROPS 5000
#define THRESHOLD 3

void create_grid(int grid[HEIGHT][WIDTH]);
void update_grid(int grid[HEIGHT][WIDTH], int x, int y);
void print_grid(int grid[HEIGHT][WIDTH]);

int main() {
    int grid[HEIGHT][WIDTH];
    int x, y, count = 0;
    srand(time(NULL));

    create_grid(grid);

    for (int i = 0; i < DROPS; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;

        if (grid[y][x] == 0) {
            grid[y][x] = 1;
            count++;
        }
    }

    printf("Percolation occurred after %d drops.\n", count);

    return 0;
}

void create_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void update_grid(int grid[HEIGHT][WIDTH], int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;

    if (grid[y][x] == 1) {
        if (grid[y][x + 1] == 0) {
            grid[y][x + 1] = 1;
        }

        if (grid[y + 1][x] == 0) {
            grid[y + 1][x] = 1;
        }
    } else {
        int count = 0;

        if (grid[y][x - 1] == 1) count++;
        if (grid[y][x + 1] == 1) count++;
        if (grid[y - 1][x] == 1) count++;
        if (grid[y + 1][x] == 1) count++;

        if (count >= THRESHOLD) {
            grid[y][x] = 1;
        } else {
            grid[y][x] = 0;
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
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