//MISTRAL-7B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int grid[SIZE][SIZE];
    int open_sites;
} Percolation;

void print_grid(Percolation *p);
bool is_valid_move(int row, int col, Percolation *p);
bool fill(int row, int col, Percolation *p);
bool percolates(Percolation *p);

int main() {
    Percolation simulation;
    int i, j;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            simulation.grid[i][j] = 0;
        }
        simulation.grid[i][rand() % SIZE] = 1;
        simulation.open_sites++;
    }

    print_grid(&simulation);

    while (simulation.open_sites > 0 && !percolates(&simulation)) {
        int row, col;

        do {
            row = rand() % SIZE;
            col = rand() % SIZE;
        } while (!is_valid_move(row, col, &simulation));

        fill(row, col, &simulation);
        print_grid(&simulation);
    }

    if (percolates(&simulation)) {
        printf("Percolation occurred!\n");
    } else {
        printf("No percolation after %d steps.\n", simulation.open_sites);
    }

    return 0;
}

void print_grid(Percolation *p) {
    int i, j;

    printf("Grid:\n");

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", p->grid[i][j]);
        }
        printf("\n");
    }

    printf("Open sites: %d\n", p->open_sites);
}

bool is_valid_move(int row, int col, Percolation *p) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE && p->grid[row][col] == 0;
}

bool fill(int row, int col, Percolation *p) {
    int dr[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    int i;

    p->grid[row][col] = 1;
    p->open_sites--;

    for (i = 0; i < 4; i++) {
        if (fill(row + dr[i][0], col + dr[i][1], p)) {
            return true;
        }
    }

    return false;
}

bool percolates(Percolation *p) {
    int i;

    for (i = 0; i < SIZE; i++) {
        if (p->grid[SIZE - 1][i] != 1) {
            return false;
        }
    }

    return true;
}