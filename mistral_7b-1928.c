//MISTRAL-7B DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 64

typedef struct { int x, y; } point;

point neigbours[8] = { {-1, -1}, {-1, 0}, {-1, 1}, {0, -1}, {0, 1}, {1, -1}, {1, 0}, {1, 1} };

bool in_bounds(int x, int y) { return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT; }

int count_neighbours(int grid[WIDTH][HEIGHT], int x, int y) {
    int count = 0;
    for (int i = 0; i < 8; i++)
        if (in_bounds(x + neigbours[i].x, y + neigbours[i].y) && grid[x + neigbours[i].x][y + neigbours[i].y] == 1)
            count++;
    return count;
}

void print_grid(int grid[WIDTH][HEIGHT]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[x][y] == 1 ? '#' : '.');
            if (x == WIDTH - 1)
                putchar('\n');
        }
    }
}

void next_generation(int grid[WIDTH][HEIGHT]) {
    int new_grid[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            new_grid[x][y] = (count_neighbours(grid, x, y) == 3 || (grid[x][y] && count_neighbours(grid, x, y) == 2)) ? 1 : 0;
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            grid[x][y] = new_grid[x][y];
}

int main(void) {
    srand(time(NULL));

    int grid[WIDTH][HEIGHT];
    for (int y = 0; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            grid[x][y] = rand() % 2;

    putchar('P');
    for (int i = 0; i < 5; i++) {
        next_generation(grid);
        print_grid(grid);
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}