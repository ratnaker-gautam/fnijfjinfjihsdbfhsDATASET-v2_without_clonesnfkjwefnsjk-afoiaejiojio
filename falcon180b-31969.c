//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 40
#define MAX_DROPS 1000

int grid[MAX_ROWS][MAX_COLS];
int num_drops = 0;
int num_flow = 0;
int num_cascade = 0;

void init_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j] = 0;
        }
    }
}

void draw_grid() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void drop(int row, int col) {
    if (row < 0 || row >= MAX_ROWS || col < 0 || col >= MAX_COLS) {
        return;
    }
    if (grid[row][col] == 0) {
        grid[row][col] = 1;
        num_drops++;
    }
}

void flow(int row, int col) {
    if (row < 0 || row >= MAX_ROWS || col < 0 || col >= MAX_COLS) {
        return;
    }
    if (grid[row][col] == 1) {
        grid[row][col] = 2;
        num_flow++;
    }
}

void cascade(int row, int col) {
    if (row < 0 || row >= MAX_ROWS || col < 0 || col >= MAX_COLS) {
        return;
    }
    if (grid[row][col] == 1) {
        grid[row][col] = 3;
        num_cascade++;
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < MAX_DROPS; i++) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        drop(row, col);
    }
    draw_grid();
    printf("Drops: %d, Flow: %d, Cascade: %d\n", num_drops, num_flow, num_cascade);
    return 0;
}