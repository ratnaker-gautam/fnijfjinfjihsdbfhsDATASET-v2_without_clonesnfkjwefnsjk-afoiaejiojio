//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define P 0.5
#define N_STEPS 10000

int grid[HEIGHT][WIDTH];
int num_infected = 0;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void infect(int x, int y) {
    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            num_infected++;
        }
    }
}

void check_neighbors(int x, int y) {
    int neighbors = 0;
    if (x > 0 && grid[x - 1][y] == 1) {
        neighbors++;
    }
    if (x < HEIGHT - 1 && grid[x + 1][y] == 1) {
        neighbors++;
    }
    if (y > 0 && grid[x][y - 1] == 1) {
        neighbors++;
    }
    if (y < WIDTH - 1 && grid[x][y + 1] == 1) {
        neighbors++;
    }
    if (neighbors == 1) {
        infect(x, y);
    } else if (neighbors > 1) {
        grid[x][y] = 0;
        num_infected--;
    }
}

int main() {
    srand(time(0));
    init_grid();
    for (int i = 0; i < N_STEPS; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            for (int k = 0; k < WIDTH; k++) {
                check_neighbors(j, k);
            }
        }
        print_grid();
        printf("Infected cells: %d\n", num_infected);
        fflush(stdout);
    }
    return 0;
}