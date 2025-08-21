//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 5000
#define THRESHOLD 3
#define EMPTY '.'
#define FULL '#'

void init(char grid[HEIGHT][WIDTH]);
void print_grid(const char grid[HEIGHT][WIDTH]);
void percolate(char grid[HEIGHT][WIDTH]);
void add_drop(int x, int y, char grid[HEIGHT][WIDTH]);
int count_neighbors(int x, int y, const char grid[HEIGHT][WIDTH]);

int main() {
    srand(time(0));

    char grid[HEIGHT][WIDTH] = { { EMPTY } };

    init(grid);

    for (int i = 0; i < DROPS; ++i) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;

        if (grid[x][y] == EMPTY) {
            add_drop(x, y, grid);
        }
    }

    print_grid(grid);

    percolate(grid);

    print_grid(grid);

    return 0;
}

void init(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = EMPTY;
        }
    }
}

void print_grid(const char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void percolate(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j] == FULL && count_neighbors(i, j, grid) > THRESHOLD) {
                grid[i][j] = EMPTY;
            }
        }
    }
}

void add_drop(int x, int y, char grid[HEIGHT][WIDTH]) {
    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
        if (grid[x][y] == EMPTY) {
            grid[x][y] = FULL;
        }
    }
}

int count_neighbors(int x, int y, const char grid[HEIGHT][WIDTH]) {
    int count = 0;

    if (x > 0 && grid[x - 1][y] == FULL) {
        ++count;
    }

    if (x < HEIGHT - 1 && grid[x + 1][y] == FULL) {
        ++count;
    }

    if (y > 0 && grid[x][y - 1] == FULL) {
        ++count;
    }

    if (y < WIDTH - 1 && grid[x][y + 1] == FULL) {
        ++count;
    }

    return count;
}