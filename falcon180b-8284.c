//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

// Function prototypes
void init(int grid[HEIGHT][WIDTH]);
void boundary(int grid[HEIGHT][WIDTH]);
int count_neighbors(int x, int y, int grid[HEIGHT][WIDTH]);
void percolate(int x, int y, int grid[HEIGHT][WIDTH]);
void print_grid(int grid[HEIGHT][WIDTH]);

int main() {
    srand(time(NULL));
    int grid[HEIGHT][WIDTH];
    init(grid);
    boundary(grid);

    int drops = 0;
    while (drops < DROPS) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            percolate(x, y, grid);
            drops++;
        }
    }

    print_grid(grid);
    return 0;
}

void init(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void boundary(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        grid[i][0] = 1;
        grid[i][WIDTH - 1] = 1;
    }

    for (int j = 0; j < WIDTH; j++) {
        grid[0][j] = 1;
        grid[HEIGHT - 1][j] = 1;
    }
}

int count_neighbors(int x, int y, int grid[HEIGHT][WIDTH]) {
    int count = 0;
    if (grid[x - 1][y] == 1) count++;
    if (grid[x + 1][y] == 1) count++;
    if (grid[x][y - 1] == 1) count++;
    if (grid[x][y + 1] == 1) count++;

    return count;
}

void percolate(int x, int y, int grid[HEIGHT][WIDTH]) {
    if (y > 0 && grid[x][y - 1] == 0) {
        grid[x][y - 1] = 1;
        percolate(x, y - 1, grid);
    }

    if (y < WIDTH - 1 && grid[x][y + 1] == 0) {
        grid[x][y + 1] = 1;
        percolate(x, y + 1, grid);
    }

    if (x > 0 && grid[x - 1][y] == 0) {
        grid[x - 1][y] = 1;
        percolate(x - 1, y, grid);
    }

    if (x < HEIGHT - 1 && grid[x + 1][y] == 0) {
        grid[x + 1][y] = 1;
        percolate(x + 1, y, grid);
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 0) {
                printf("  ");
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}