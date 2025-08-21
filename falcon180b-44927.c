//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define POROSITY 0.5
#define THRESHOLD 3
#define DROP_SIZE 100
#define NUM_DROPS 1000

int grid[ROWS][COLS];
int drops[NUM_DROPS];
int num_drops = 0;
int connected = 0;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void init_drops() {
    srand(time(NULL));
    for (int i = 0; i < NUM_DROPS; i++) {
        drops[i] = rand() % (ROWS - 1) + 1;
        drops[i] *= COLS;
        drops[i] += rand() % COLS + 1;
    }
}

void drop(int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        return;
    }
    if (grid[r][c] == 0) {
        grid[r][c] = 1;
        connected = 1;
    }
}

void percolate() {
    for (int i = 0; i < NUM_DROPS; i++) {
        drop(drops[i] / COLS, drops[i] % COLS);
    }
}

int count_connected() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    init_grid();
    init_drops();
    percolate();
    int num_connected = count_connected();
    printf("Number of connected drops: %d\n", num_connected);
    return 0;
}