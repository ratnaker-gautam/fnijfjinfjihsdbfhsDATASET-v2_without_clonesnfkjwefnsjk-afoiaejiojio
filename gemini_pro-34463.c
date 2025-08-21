//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define GRID_WIDTH  80
#define GRID_HEIGHT 25

#define ALIVE  '*'
#define DEAD   ' '

struct grid {
    char cells[GRID_WIDTH][GRID_HEIGHT];
};

void init_grid(struct grid *grid) {
    for (int x = 0; x < GRID_WIDTH; x++) {
        for (int y = 0; y < GRID_HEIGHT; y++) {
            grid->cells[x][y] = DEAD;
        }
    }
}

void print_grid(struct grid *grid) {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            printf("%c", grid->cells[x][y]);
        }
        printf("\n");
    }
}

int count_neighbors(struct grid *grid, int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            int nx = (x + dx + GRID_WIDTH) % GRID_WIDTH;
            int ny = (y + dy + GRID_HEIGHT) % GRID_HEIGHT;
            if (grid->cells[nx][ny] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void update_grid(struct grid *grid) {
    struct grid new_grid;
    init_grid(&new_grid);

    for (int x = 0; x < GRID_WIDTH; x++) {
        for (int y = 0; y < GRID_HEIGHT; y++) {
            int neighbors = count_neighbors(grid, x, y);
            if (grid->cells[x][y] == ALIVE) {
                if (neighbors == 2 || neighbors == 3) {
                    new_grid.cells[x][y] = ALIVE;
                } else {
                    new_grid.cells[x][y] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    new_grid.cells[x][y] = ALIVE;
                } else {
                    new_grid.cells[x][y] = DEAD;
                }
            }
        }
    }
    *grid = new_grid;
}

int main() {
    struct grid grid;
    init_grid(&grid);

    // Wow! Look at these wacky shapes!
    grid.cells[20][10] = ALIVE;
    grid.cells[21][10] = ALIVE;
    grid.cells[22][10] = ALIVE;
    grid.cells[20][11] = ALIVE;
    grid.cells[22][11] = ALIVE;

    grid.cells[40][15] = ALIVE;
    grid.cells[41][15] = ALIVE;
    grid.cells[42][15] = ALIVE;
    grid.cells[40][16] = ALIVE;
    grid.cells[42][16] = ALIVE;
    grid.cells[40][17] = ALIVE;

    grid.cells[60][20] = ALIVE;
    grid.cells[61][20] = ALIVE;
    grid.cells[62][20] = ALIVE;
    grid.cells[60][21] = ALIVE;
    grid.cells[62][21] = ALIVE;
    grid.cells[60][22] = ALIVE;
    grid.cells[61][22] = ALIVE;

    print_grid(&grid);

    for (int i = 0; i < 10; i++) {
        update_grid(&grid);
        print_grid(&grid);
        printf("\n");
    }

    return 0;
}