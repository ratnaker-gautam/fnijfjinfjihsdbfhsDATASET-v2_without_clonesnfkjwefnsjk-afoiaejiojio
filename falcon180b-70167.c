//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int grid[ROWS][COLS];
int drops;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) count++;
    if (x < COLS-1 && grid[x+1][y] == 1) count++;
    if (y > 0 && grid[x][y-1] == 1) count++;
    if (y < ROWS-1 && grid[x][y+1] == 1) count++;
    return count;
}

void percolate_drop(int x, int y) {
    if (y == COLS-1) {
        printf("Drop fell off the grid.\n");
        return;
    }

    if (grid[x][y+1] == 0) {
        grid[x][y] = 0;
        grid[x][y+1] = 1;
    } else {
        grid[x][y] = 0;
    }
}

void simulate_percolation() {
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            drops++;

            int neighbors = count_neighbors(x, y);

            if (neighbors == THRESHOLD) {
                percolate_drop(x, y);
            }
        }
    }

    print_grid();
    printf("Total drops: %d\n", drops);
}

int main() {
    simulate_percolation();

    return 0;
}