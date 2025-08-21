//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define N 10
bool grid[N][N]; // 2D grid to represent the percolation system
int water_level = 0; // current water level
int sites_drained = 0; // number of sites drained

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%d ", grid[i][j]);
        printf("\n");
    }
}

bool is_valid_move(int x, int y) {
    return x >= 0 && x < N && y >= 0 && y < N;
}

int neighbors_count(int x, int y) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;

            int nx = x + i;
            int ny = y + j;

            if (is_valid_move(nx, ny) && grid[nx][ny])
                count++;
        }
    }

    return count;
}

bool drain_site(int x, int y) {
    if (!grid[x][y] || !is_valid_move(x, y))
        return false;

    grid[x][y] = false;
    water_level -= neighbors_count(x, y);
    sites_drained++;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;

            int nx = x + i;
            int ny = y + j;

            if (is_valid_move(nx, ny) && grid[nx][ny])
                drain_site(nx, ny);
        }
    }

    return true;
}

void fill_grid_with_water() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = true;
            water_level++;
        }
    }
}

void percolation_simulator() {
    fill_grid_with_water();

    srand(time(NULL));

    while (water_level > 0) {
        int x, y;
        x = rand() % N;
        y = rand() % N;

        if (drain_site(x, y))
            printf("Water level: %d, Sites drained: %d\n", water_level, sites_drained);
    }

    printf("All water has drained.\n");
}

int main() {
    percolation_simulator();
    return 0;
}