//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 100

int grid[SIZE][SIZE];
int num_drops = 0;
int top = 0;
int bottom = SIZE - 1;
int left = 0;
int right = SIZE - 1;
int drops_per_row[SIZE];

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void draw_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void add_drop(int x, int y) {
    if (x >= 0 && x < SIZE && y >= 0 && y < SIZE) {
        grid[x][y] = 1;
        num_drops++;
    }
}

void percolate() {
    int x = rand() % SIZE;
    int y = rand() % SIZE;

    if (x == 0 || x == SIZE - 1 || y == 0 || y == SIZE - 1) {
        add_drop(x, y);
        return;
    }

    if (grid[x][y] == 0 && grid[x - 1][y] == 1 && grid[x + 1][y] == 1 && grid[x][y - 1] == 1 && grid[x][y + 1] == 1) {
        add_drop(x, y);
    }
}

int main() {
    srand(time(NULL));

    init_grid();

    for (int i = 0; i < DROPS; i++) {
        percolate();
    }

    draw_grid();

    printf("Total drops: %d\n", num_drops);

    return 0;
}