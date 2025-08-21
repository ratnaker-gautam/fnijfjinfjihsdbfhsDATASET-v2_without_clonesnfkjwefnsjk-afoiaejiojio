//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10
#define NUM_TRIES 1000

typedef struct {
    int grid[SIZE][SIZE];
    int open_sites;
} Percolation;

void print_grid(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }
}

bool is_valid(int x, int y, Percolation *p) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE && p->grid[x][y] == 0;
}

void open_site(Percolation *p, int x, int y) {
    if (!is_valid(x, y, p)) return;

    p->grid[x][y] = 1;
    p->open_sites++;

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (!dx && !dy) continue;

            int nx = x + dx, ny = y + dy;
            open_site(p, nx, ny);
        }
    }
}

bool percolates(Percolation *p) {
    for (int i = 0; i < SIZE; i++) {
        if (p->grid[SIZE - 1][i] == 0) return false;
    }

    return true;
}

void random_site(Percolation *p) {
    int x, y;

    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (p->grid[x][y] != 0);

    open_site(p, x, y);
}

int main() {
    srand(time(NULL));

    Percolation p = { 0 };

    for (int i = 0; i < SIZE * SIZE; i++) {
        if (p.open_sites >= SIZE * SIZE / 2) {
            print_grid(&p);
            if (percolates(&p)) {
                printf("Percolation occurs!\n");
                break;
            }
            p.open_sites--;
            continue;
        }

        random_site(&p);
    }

    for (int i = 0; i < NUM_TRIES; i++) {
        random_site(&p);
    }

    if (p.open_sites != SIZE * SIZE) {
        printf("Failed to reach full saturation after %d tries.\n", NUM_TRIES);
    }

    return 0;
}