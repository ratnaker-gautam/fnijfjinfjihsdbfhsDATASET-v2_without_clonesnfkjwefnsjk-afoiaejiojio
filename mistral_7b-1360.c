//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

bool grid[WIDTH][HEIGHT];

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(grid[j][i] ? "#" : ".");
        }
        printf("\n");
    }
}

void fill_neighbors(int x, int y) {
    if (x > 0 && grid[x - 1][y]) fill_neighbors(x - 1, y);
    if (x < WIDTH - 1 && grid[x + 1][y]) fill_neighbors(x + 1, y);
    if (y > 0 && grid[x][y - 1]) fill_neighbors(x, y - 1);
    if (y < HEIGHT - 1 && grid[x][y + 1]) fill_neighbors(x, y + 1);

    grid[x][y] = true;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = (rand() % 10 < 5);
        }
    }

    int x, y;
    do {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    } while (grid[x][y]);

    fill_neighbors(x, y);

    printf("Percolation state after %d random fill attempts:\n", (WIDTH * HEIGHT) / 2);
    print_grid();

    return 0;
}