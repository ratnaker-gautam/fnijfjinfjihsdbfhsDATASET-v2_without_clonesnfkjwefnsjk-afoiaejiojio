//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];

void init()
{
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y)
{
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        grid[y][x] = 1;
    }
}

int count_neighbors(int x, int y)
{
    int count = 0;

    if (x > 0 && grid[y][x - 1] == 1) {
        count++;
    }

    if (y > 0 && grid[y - 1][x] == 1) {
        count++;
    }

    if (x < WIDTH - 1 && grid[y][x + 1] == 1) {
        count++;
    }

    if (y < HEIGHT - 1 && grid[y + 1][x] == 1) {
        count++;
    }

    return count;
}

void percolate(int x, int y)
{
    if (y == HEIGHT - 1) {
        printf("Drop reached the bottom at (%d,%d)\n", x, y);
    } else if (count_neighbors(x, y) >= THRESHOLD) {
        grid[y][x] = -1;
        percolate(x, y + 1);
    } else {
        grid[y][x] = 0;
    }
}

int main()
{
    srand(time(NULL));

    init();

    int i;

    for (i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        add_drop(x, y);
    }

    for (i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                percolate(j, i);
            }
        }
    }

    return 0;
}