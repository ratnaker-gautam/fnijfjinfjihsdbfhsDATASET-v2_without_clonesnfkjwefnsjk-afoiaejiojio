//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <time.h>

#define N 10
#define M 10

typedef struct {
    int grid[N][M];
    int w, h;
} Grid;

void print_grid(const Grid *g) {
    for (int i = 0; i < g->h; ++i) {
        for (int j = 0; j < g->w; ++j)
            printf("%d ", g->grid[i][j]);
        printf("\n");
    }
}

bool is_valid(const Grid *g, int x, int y) {
    return x >= 0 && x < g->h && y >= 0 && y < g->w;
}

void flood_fill(Grid *g, int x, int y) {
    g->grid[x][y] = 1;

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (!is_valid(g, x + dx, y + dy) || g->grid[x + dx][y + dy] == 1)
                continue;

            flood_fill(g, x + dx, y + dy);
        }
    }
}

void percolate(Grid *g) {
    int source_x, source_y;

    do {
        srand(time(NULL));
        source_x = rand() % g->h;
        source_y = rand() % g->w;
    } while (g->grid[source_x][source_y] == 1);

    flood_fill(g, source_x, source_y);
}

int main() {
    Grid g = { 0 };
    g.w = N;
    g.h = M;

    for (int i = 0; i < g.h; ++i) {
        for (int j = 0; j < g.w; ++j) {
            if (i == 0 || i == g.h - 1 || j == 0 || j == g.w - 1)
                g.grid[i][j] = 1;
            else
                g.grid[i][j] = 0;
        }
    }

    print_grid(&g);
    percolate(&g);
    print_grid(&g);

    return 0;
}