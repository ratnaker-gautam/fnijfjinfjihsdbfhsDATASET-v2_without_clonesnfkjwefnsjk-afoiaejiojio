//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define BOUNDS (HEIGHT + 2) * WIDTH
#define DROPS 5000
#define THRESHOLD 3

int grid[HEIGHT + 2][WIDTH + 2];
int drops = 0;
int threshold = THRESHOLD;

void init_grid() {
    for (int i = 0; i <= HEIGHT + 1; i++) {
        for (int j = 0; j <= WIDTH + 1; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i <= HEIGHT + 1; i++) {
        for (int j = 0; j <= WIDTH + 1; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_bounds(int x, int y) {
    return (x >= 0 && x < BOUNDS && y >= 0 && y < BOUNDS);
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (grid[x - 1][y] == 1) {
        count++;
    }
    if (grid[x + 1][y] == 1) {
        count++;
    }
    if (grid[x][y - 1] == 1) {
        count++;
    }
    if (grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % HEIGHT + 1;
        y = rand() % WIDTH + 1;
        if (grid[x][y] == 0 && count_neighbors(x, y) == threshold) {
            grid[x][y] = 1;
            drops++;
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    percolate();
    print_grid();
    printf("Drops: %d\n", drops);
    return 0;
}