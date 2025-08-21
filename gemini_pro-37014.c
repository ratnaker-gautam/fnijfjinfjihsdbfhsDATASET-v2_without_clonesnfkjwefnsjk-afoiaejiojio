//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define GEN_MAX 1000

typedef struct {
    int x, y;
} point;

typedef struct {
    char grid[HEIGHT][WIDTH];
    int gen;
} game;

void init_game(game *g) {
    memset(g->grid, ' ', sizeof(g->grid));
    g->gen = 0;
}

void print_game(game *g) {
    printf("Generation %d\n", g->gen);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(g->grid[y][x]);
        }
        putchar('\n');
    }
}

int count_neighbors(game *g, point p) {
    int count = 0;
    for (int y = -1; y <= 1; y++) {
        for (int x = -1; x <= 1; x++) {
            if (x == 0 && y == 0) continue;
            if (g->grid[(p.y + y + HEIGHT) % HEIGHT][(p.x + x + WIDTH) % WIDTH] == '*') {
                count++;
            }
        }
    }
    return count;
}

void update_game(game *g) {
    char new_grid[HEIGHT][WIDTH];
    memcpy(new_grid, g->grid, sizeof(new_grid));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            point p = {x, y};
            int neighbors = count_neighbors(g, p);

            if (g->grid[y][x] == '*') {
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[y][x] = ' ';
                }
            } else {
                if (neighbors == 3) {
                    new_grid[y][x] = '*';
                }
            }
        }
    }

    memcpy(g->grid, new_grid, sizeof(new_grid));
    g->gen++;
}

int main() {
    game g;
    init_game(&g);

    // Set up initial pattern
    g.grid[10][10] = '*';
    g.grid[10][11] = '*';
    g.grid[10][12] = '*';
    g.grid[11][11] = '*';

    print_game(&g);

    // Run the simulation
    for (int i = 0; i < GEN_MAX; i++) {
        update_game(&g);
        print_game(&g);
        getchar();
    }

    return 0;
}