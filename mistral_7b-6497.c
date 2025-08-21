//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25
#define GRID_SIZE (WIDTH * HEIGHT)

typedef struct {
    int x, y;
} point;

bool grid[WIDTH][HEIGHT];
point puddles[GRID_SIZE];
int puddle_count = 0;

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(grid[j][i] ? "██" : "█.");
        }
        printf("\n");
    }
}

bool random_point_in_grid(int *x, int *y) {
    bool valid = false;
    int attempts = 0;

    while (!valid && attempts < 100) {
        *x = rand() % WIDTH;
        *y = rand() % HEIGHT;
        valid = grid[*x][*y] == false;
        attempts++;
    }

    return valid;
}

void add_puddle(int x, int y) {
    puddles[puddle_count++] = (point){x, y};
    grid[x][y] = true;
}

bool site_is_connected(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return false;
    }

    if (grid[x][y] == true) {
        return true;
    }

    grid[x][y] = true;

    bool connected = false;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) {
                continue;
            }

            if (site_is_connected(x + dx, y + dy)) {
                connected = true;
                break;
            }
        }

        if (connected) {
            break;
        }
    }

    grid[x][y] = false;
    return connected;
}

void simulate_rain() {
    while (puddle_count < GRID_SIZE) {
        int x, y;

        if (!random_point_in_grid(&x, &y)) {
            continue;
        }

        add_puddle(x, y);

        if (!site_is_connected(x, y)) {
            continue;
        }

        for (int i = 0; i < puddle_count; i++) {
            point current_puddle = puddles[i];
            if (abs(current_puddle.x - x) + abs(current_puddle.y - y) <= 2) {
                add_puddle(current_puddle.x, current_puddle.y);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    memset(grid, false, sizeof(grid));

    print_grid();
    printf("\nRain starting...\n");

    clock_t start = clock();
    simulate_rain();
    clock_t end = clock();

    double elapsed_secs = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nPercolation Simulation completed in %.2f seconds.\n", elapsed_secs);

    print_grid();

    return 0;
}