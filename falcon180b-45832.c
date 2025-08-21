//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init()
{
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = rand() % 2;
        }
    }
}

void draw()
{
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check(int x, int y)
{
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return 0;
    }
    return grid[x][y];
}

void percolate()
{
    int x, y;
    for (int i = 0; i < DROPS; ++i) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (check(x, y) == 1) {
            count++;
            grid[x][y] = 0;
        }
    }
}

int main()
{
    init();
    draw();
    percolate();
    draw();
    printf("Threshold: %d\n", THRESHOLD);
    printf("Count: %d\n", count);
    return 0;
}