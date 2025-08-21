//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define NUM_TRIES 1000

typedef struct {
    int grid[SIZE][SIZE];
    int open[SIZE][SIZE];
} Percolation;

void initialize(Percolation *perc) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            perc->grid[i][j] = 0;
            perc->open[i][j] = 1;
        }
    }
}

void print_grid(Percolation perc) {
    int i, j;

    printf("---------------------\n");
    for (i = 0; i < SIZE; i++) {
        printf("|");
        for (j = 0; j < SIZE; j++) {
            if (i == 0) printf(" %2d |", j);
            else printf(" %2d", perc.grid[i][j]);
        }
        printf("\n");
        if (i != SIZE - 1) printf("---------------------\n");
    }
}

void percolate(Percolation *perc, int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) return;
    if (perc->grid[x][y] == 0) {
        perc->grid[x][y] = 1;
        perc->open[x][y] = 0;

        if (x > 0 && perc->open[x - 1][y]) percolate(perc, x - 1, y);
        if (x < SIZE - 1 && perc->open[x + 1][y]) percolate(perc, x + 1, y);
        if (y > 0 && perc->open[x][y - 1]) percolate(perc, x, y - 1);
        if (y < SIZE - 1 && perc->open[x][y + 1]) percolate(perc, x, y + 1);
    }
}

int main() {
    srand(time(NULL));
    Percolation perc;
    int i, j, open_count = 0;

    initialize(&perc);

    for (i = 0; i < NUM_TRIES; i++) {
        j = rand() % SIZE;
        int x = rand() % SIZE;
        percolate(&perc, x, j);
        open_count += perc.open[x][j];
    }

    print_grid(perc);
    printf("Open Sites: %d\n", open_count);

    return 0;
}