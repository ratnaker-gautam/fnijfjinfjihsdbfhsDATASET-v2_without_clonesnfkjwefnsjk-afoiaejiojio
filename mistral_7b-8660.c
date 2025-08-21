//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: scalable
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

bool is_valid(int row, int col, Percolation *p) {
    return row > 0 && row < SIZE && col > 0 && col < SIZE && p->grid[row][col] == 0;
}

bool percolate(Percolation *p, int row, int col) {
    if (!is_valid(row, col, p)) {
        return false;
    }

    p->grid[row][col] = 1;
    p->open_sites--;

    if (row == SIZE) {
        return true;
    }

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }

            if (percolate(p, row + i, col + j)) {
                return true;
            }
        }
    }

    return false;
}

void simulate(Percolation *p) {
    srand(time(NULL));

    for (int i = 0; i < NUM_TRIES; i++) {
        int row = rand() % SIZE;
        int col = rand() % SIZE;

        if (!percolate(p, row, col)) {
            p->open_sites++;
        }

        if (p->open_sites == 0) {
            break;
        }
    }
}

int main() {
    Percolation p;
    p.open_sites = SIZE * SIZE;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            p.grid[i][j] = 0;
        }
    }

    simulate(&p);

    printf("Open sites after %d tries: %d\n", NUM_TRIES, p.open_sites);
    print_grid(&p);

    return 0;
}