//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int grid[WIDTH][HEIGHT];
    int opened;
} Percolation;

void print_grid(Percolation *p) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%d ", p->grid[j][i]);
        }
        printf("\n");
    }
}

bool is_valid(int x, int y, Percolation *p) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && p->grid[x][y] == 0;
}

void open(int x, int y, Percolation *p) {
    if (!is_valid(x, y, p)) return;

    p->grid[x][y] = 1;
    p->opened++;

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (!dx && !dy) continue;

            int nx = x + dx, ny = y + dy;
            open(nx, ny, p);
        }
    }
}

bool percolates(Percolation *p) {
    for (int i = 0; i < HEIGHT; ++i) {
        if (p->grid[0][i] == 0) return false;
    }
    return true;
}

int main(void) {
    srand(time(NULL));

    Percolation p = {0};

    // Fill the grid with random 0's and 1's
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            p.grid[j][i] = rand() % 2;
        }
    }

    int x, y;
    do {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
    } while (p.grid[x][y] != 0);

    open(x, y, &p);
    printf("Opening (%d, %d)\n", x, y);

    print_grid(&p);

    if (percolates(&p)) {
        printf("Percolation occurs!\n");
    } else {
        printf("No percolation occurs.\n");
    }

    return 0;
}