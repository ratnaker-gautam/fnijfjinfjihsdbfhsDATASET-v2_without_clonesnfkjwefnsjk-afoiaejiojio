//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: future-proof
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <inttypes.h>
#include <math.h>

#define WIDTH  80
#define HEIGHT 24

typedef enum {
    CELL_DEAD,
    CELL_ALIVE
} CellState;

typedef struct {
    CellState state;
    uint8_t neighbour_count;
} Cell;

Cell grid[HEIGHT][WIDTH];

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].state = rand() % 2 == 0 ? CELL_DEAD : CELL_ALIVE;
            grid[i][j].neighbour_count = 0;
        }
    }
}

void count_neighbours() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j].neighbour_count = 0;
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    if (di == 0 && dj == 0) continue;
                    int ni = (i + di + HEIGHT) % HEIGHT;
                    int nj = (j + dj + WIDTH) % WIDTH;
                    if (grid[ni][nj].state == CELL_ALIVE) {
                        grid[i][j].neighbour_count++;
                    }
                }
            }
        }
    }
}

void update_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j].state == CELL_ALIVE) {
                if (grid[i][j].neighbour_count < 2 || grid[i][j].neighbour_count > 3) {
                    grid[i][j].state = CELL_DEAD;
                }
            } else if (grid[i][j].neighbour_count == 3) {
                grid[i][j].state = CELL_ALIVE;
            }
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j].state == CELL_DEAD ? ' ' : '█');
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    while (1) {
        count_neighbours();
        update_grid();
        print_grid();
        usleep(100000);
    }

    return 0;
}