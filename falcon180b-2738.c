//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define NUM_CELLS (WIDTH * HEIGHT)
#define NEIGHBOR_COUNT 9

typedef struct {
    int x, y;
} Cell;

Cell cells[NUM_CELLS];

void init_cells() {
    for (int i = 0; i < NUM_CELLS; i++) {
        cells[i].x = rand() % WIDTH;
        cells[i].y = rand() % HEIGHT;
    }
}

void print_cells() {
    for (int i = 0; i < NUM_CELLS; i++) {
        printf("(%d,%d) ", cells[i].x, cells[i].y);
    }
    printf("\n");
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            if (cells[ny * WIDTH + nx].x == 1)
                count++;
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < NUM_CELLS; i++) {
        int neighbors = count_neighbors(cells[i].x, cells[i].y);
        if (neighbors == 2 || neighbors == 3)
            cells[i].x = 1;
        else if (neighbors > 3)
            cells[i].x = 0;
        else
            cells[i].x = 0;
    }
}

int main() {
    srand(time(NULL));
    init_cells();
    printf("Initial configuration:\n");
    print_cells();

    for (int i = 0; i < 10; i++) {
        next_generation();
        printf("Generation %d:\n", i + 1);
        print_cells();
        sleep(1);
    }

    return 0;
}