//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 200
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void display_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) count++;
    if (x < HEIGHT-1 && grid[x+1][y] == 1) count++;
    if (y > 0 && grid[x][y-1] == 1) count++;
    if (y < WIDTH-1 && grid[x][y+1] == 1) count++;
    return count;
}

void percolate(int x, int y) {
    grid[x][y] = 1;
    count++;
    if (count == DROPS) {
        printf("The system has percolated!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    int x, y;
    while (count < DROPS) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 0 && check_neighbors(x, y) == THRESHOLD) {
            percolate(x, y);
        }
    }
    display_grid();
    return 0;
}