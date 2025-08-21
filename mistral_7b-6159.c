//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

typedef struct {
    int x, y;
} cell;

#define WIDTH 25
#define HEIGHT 25
#define SITE_COUNT (WIDTH * HEIGHT)

cell grid[HEIGHT][WIDTH];
bool visited[SITE_COUNT];
int num_open_sites;

void initialize_grid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            visited[i * WIDTH + j] = false;
        }
    }

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (rand() % 2) {
                grid[i][j].x = i;
                grid[i][j].y = j;
                visited[i * WIDTH + j] = true;
                ++num_open_sites;
            }
        }
    }
}

bool is_valid_cell(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

bool percolates(int x, int y) {
    if (!is_valid_cell(x, y)) return false;

    int index = x * WIDTH + y;
    if (visited[index]) return false;

    visited[index] = true;
    ++num_open_sites;

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (!dx && !dy) continue;

            int nx = x + dx, ny = y + dy;
            if (!is_valid_cell(nx, ny)) continue;

            if (percolates(nx, ny)) {
                printf("Percolation starts at (%d, %d) and reaches (%d, %d)\n", x, y, nx, ny);
                return true;
            }
        }
    }

    return false;
}

int main() {
    initialize_grid();

    int x, y;
    printf("Enter starting coordinates (x, y): ");
    scanf("%d %d", &x, &y);

    num_open_sites = 0;
    percolates(x, y);

    if (num_open_sites == SITE_COUNT) {
        printf("Percolation reaches all sites\n");
    } else {
        printf("Percolation does not reach all sites\n");
    }

    return 0;
}