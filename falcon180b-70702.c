//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int grid[ROWS][COLS];
int num_drops;
int num_connected;
int num_disconnected;

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void add_drop(int x, int y) {
    grid[y][x] = 1;
    num_drops++;
}

void check_connectivity() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count > 1) {
        num_connected = 1;
    } else {
        num_connected = 0;
    }
}

void check_disconnectivity() {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 1) {
        num_disconnected = 1;
    } else {
        num_disconnected = 0;
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % COLS;
        int y = rand() % ROWS;
        add_drop(x, y);
    }
    check_connectivity();
    check_disconnectivity();
    printf("Number of drops: %d\n", num_drops);
    printf("Grid is connected: %s\n", num_connected? "yes" : "no");
    printf("Grid is disconnected: %s\n", num_disconnected? "yes" : "no");
    return 0;
}