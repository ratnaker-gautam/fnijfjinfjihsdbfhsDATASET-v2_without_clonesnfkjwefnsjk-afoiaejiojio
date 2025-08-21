//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define N 10
#define SITE_EMPTY 0
#define SITE_FILLED 1

typedef struct {
    int x, y;
} Point;

void print_grid(int grid[N][N]);
bool is_valid_point(int grid[N][N], Point p);
void fill_neighbors(int grid[N][N], Point p, int count);
void simulate_rain(int grid[N][N]);

int main() {
    int grid[N][N];
    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = SITE_EMPTY;
        }
    }

    simulate_rain(grid);

    print_grid(grid);

    return 0;
}

void print_grid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

bool is_valid_point(int grid[N][N], Point p) {
    return p.x >= 0 && p.x < N && p.y >= 0 && p.y < N;
}

void fill_neighbors(int grid[N][N], Point p, int count) {
    if (grid[p.x][p.y] == SITE_EMPTY) {
        grid[p.x][p.y] = SITE_FILLED;
        count++;

        if (is_valid_point(grid, (Point){p.x + 1, p.y})) fill_neighbors(grid, (Point){p.x + 1, p.y}, count);
        if (is_valid_point(grid, (Point){p.x - 1, p.y})) fill_neighbors(grid, (Point){p.x - 1, p.y}, count);
        if (is_valid_point(grid, (Point){p.x, p.y + 1})) fill_neighbors(grid, (Point){p.x, p.y + 1}, count);
        if (is_valid_point(grid, (Point){p.x, p.y - 1})) fill_neighbors(grid, (Point){p.x, p.y - 1}, count);
        if (is_valid_point(grid, (Point){p.x + 1, p.y + 1})){ fill_neighbors(grid, (Point){p.x + 1, p.y + 1}, count); fill_neighbors(grid, (Point){p.x + 1, p.y - 1}, count); }
        if (is_valid_point(grid, (Point){p.x - 1, p.y + 1})){ fill_neighbors(grid, (Point){p.x - 1, p.y + 1}, count); fill_neighbors(grid, (Point){p.x - 1, p.y - 1}, count); }
    }
}

void simulate_rain(int grid[N][N]) {
    Point rain_drop;
    rain_drop.x = rand() % N;
    rain_drop.y = rand() % N;

    if (grid[rain_drop.x][rain_drop.y] == SITE_EMPTY) {
        int count = 0;
        fill_neighbors(grid, rain_drop, count);
        printf("Raindrop at (%d, %d) filled %d sites\n", rain_drop.x, rain_drop.y, count);
    }
}