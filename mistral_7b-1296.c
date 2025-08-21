//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH  10
#define HEIGHT 10

typedef struct {
    int x, y;
} Point;

bool grid[HEIGHT][WIDTH];
const int DIRECTIONS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

bool site_is_empty(int x, int y) {
    return grid[y][x] == false;
}

void print_grid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (grid[i][j]) printf("Site %d,%d is occupied\n", j, i);
            else printf("Site %d,%d is empty\n", j, i);
        }
        printf("\n");
    }
}

bool percolate(Point origin) {
    grid[origin.y][origin.x] = true;
    int num_neighbors = 0;

    for (int i = 0; i < 4; ++i) {
        int new_x = origin.x + DIRECTIONS[i][0];
        int new_y = origin.y + DIRECTIONS[i][1];

        if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && site_is_empty(new_x, new_y)) {
            if (percolate((Point){new_x, new_y})) return true;
            num_neighbors++;
        }
    }

    return num_neighbors >= 1;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = site_is_empty(j, i) ? rand() % 2 : false;
        }
    }

    Point origin = {rand() % WIDTH, rand() % HEIGHT};

    if (percolate(origin)) {
        printf("Percolation occurred at site %d,%d\n", origin.x, origin.y);
    } else {
        printf("Percolation did NOT occur at site %d,%d\n", origin.x, origin.y);
    }

    print_grid();

    return 0;
}