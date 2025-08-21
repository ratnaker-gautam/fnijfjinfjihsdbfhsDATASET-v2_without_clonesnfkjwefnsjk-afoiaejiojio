//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define PERCOLATION_THRESHOLD (WIDTH * HEIGHT) / 2

typedef struct {
    int x, y;
} point;

point neighbors[4] = {
    {-1, 0},
    {1, 0},
    {0, -1},
    {0, 1}
};

bool grid[WIDTH][HEIGHT];
bool visited[WIDTH][HEIGHT];
int num_open_cells;

void print_grid() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c ", grid[j][i] ? "O" : ".");
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }

    if (!visited[x][y] && grid[x][y]) {
        visited[x][y] = true;
        num_open_cells++;
        grid[x][y] = false;

        for (int i = 0; i < 4; i++) {
            int nx = x + neighbors[i].x;
            int ny = y + neighbors[i].y;
            percolate(nx, ny);
        }
    }
}

bool simulate() {
    int x, y;
    bool first_open = true;

    memset(grid, 0, sizeof(grid));
    memset(visited, 0, sizeof(visited));
    num_open_cells = 0;

    srand(time(NULL));

    do {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;

        if (!grid[x][y]) {
            if (first_open) {
                first_open = false;
                printf("First open cell at (%d, %d)\n", x, y);
            }
            grid[x][y] = true;
            percolate(x, y);
        }
    } while (num_open_cells < PERCOLATION_THRESHOLD);

    print_grid();

    return true;
}

int main() {
    simulate();
    return 0;
}